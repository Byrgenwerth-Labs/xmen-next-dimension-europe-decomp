#!/usr/bin/env python3
"""Extract and assemble PS2 .vutext or standalone .vudata without an SDK.

    python vu.py extract game.elf src
    python vu.py build src program.bin
    python vu.py check game.elf src
    python vu.py verify game.elf src path/to/ee-dvp-as.exe

Files are concatenated in filename order. If .vutext is empty, the upload
stream lives in .vudata and each file starts with .data for dvp-as.
For stripped .vudata, an optional project config/symbols.csv supplies names.
Labels are local to a file. Their value in a DMA address or .word is an EE
byte address, in a branch a VU instruction number. MPG sets the VU PC.
Intervening VIF words don't advance it. A label just before the next
packet can thus also denote the VU end PC.

Sources go straight to ee-dvp-as. ;@base records the EE origin, .space
with ;@open reserves a named external asset, and ;@bits retains unused
GIF register bits. An MPG label "name" has an EE counterpart "_$name".
Branch expressions use byte addends (one VU1 wrap is 0x4000 bytes).
"""
import argparse
from collections import defaultdict
import csv
from dataclasses import dataclass
from functools import lru_cache
from pathlib import Path
import re
import struct
import sys
import subprocess
import tempfile


def require(condition, message):
    if not condition:
        raise ValueError(message)


def number(s):
    return int(s, 10 if re.fullmatch(r'[+-]?[0-9]+', s) else 0)


def field(n, width, signed=False):
    limit = 1 << width
    offset = limit // 2 if signed else 0
    require(0 <= n + offset < limit, f"{n} out of range for {width} bits")
    return n & (limit - 1)


def signed(n, width):
    sign = 1 << (width - 1)
    return (n & (sign - 1)) - (n & sign)


def bits32(s):
    n = number(s)
    return field(n, 32, n < 0)


def float_bits(s):
    return struct.unpack('<I', struct.pack('<f', float(s)))[0]


@lru_cache(None)
def decimal(w):
    if w & 0x7f800000 == 0x7f800000:
        return f'0x{w:08x}'  # preserve exceptional bit patterns verbatim
    f = struct.unpack('<f', struct.pack('<I', w))[0]
    if f.is_integer() and abs(f) < 1e9:
        return f'{f:.1f}'
    for digits in range(1, 10):
        s = format(f, f'.{digits}g')
        try:
            if float_bits(s) == w:
                return s if '.' in s or 'e' in s else s + '.0'
        except OverflowError:
            pass
    raise ValueError(f'no single-precision rendering of {w:#x}')


# VU instruction descriptions. D, S, T occupy bits 6, 11, 16, respectively.
# Lower-case d/s/t use VI, upper-case use VF. S* and T* select a component
# independently, while Tx etc. repeat a broadcast encoded in the opcode.
LANES = "xyzw"
FLAGS = "IEMDT"
BRANCHES = (32, 33, 40, 41, 44, 45, 46, 47)
REG = {'D': 6, 'S': 11, 'T': 16}
MEMORY = {'off(s)': 's', 'off(t)': 't', '(s)': 's',
          '(s++)': 's', '(t++)': 't', '(--s)': 's', '(--t)': 't'}


def operand_mask(kind):
    if kind in MEMORY:
        return operand_mask(MEMORY[kind]) | (2047 if kind.startswith('off') else 0)
    if kind in ('S*', 'T*'):
        return operand_mask(kind[0]) | (3 << (21 if kind == 'S*' else 23))
    if kind != 'target' and kind[0] in 'DSTdst':
        return (31 if kind[0].isupper() else 15) << REG[kind[0].upper()]
    return {'imm5': 31 << 6, 'imm15': 0x1e007ff, 'imm12': 0x2007ff,
            'imm24': 0xffffff, 'target': 2047}.get(kind, 0)


@dataclass(frozen=True)
class Form:
    name: str
    base: int
    args: tuple
    mask: bool
    unused: int


UPPER, LOWER = {}, {}
UDECODE, LDECODE = {}, {}


def special(index):
    return ((index & ~3) << 4) | 0x3c | (index & 3)


def define(upper, name, base, args='', mask=False):
    used = 0xf800003f if upper else 0xfe000000
    if upper or base >> 25 == 64:
        used |= 2047 if base & 63 >= 60 else 63
    if mask:
        used |= 15 << 21
    for arg in args.split():
        used |= operand_mask(arg)
    form = Form(name, base, tuple(args.split()), mask, 0xffffffff ^ used)
    (UPPER if upper else LOWER)[name.upper()] = form
    (UDECODE if upper else LDECODE)[base] = form


def make_tables():
    for group, op in enumerate('ADD SUB MADD MSUB MAX MINI MUL'.split()):
        for i, lane in enumerate(LANES):
            code = group * 4 + i
            define(True, op + lane, code, 'D S T' + lane, True)
            if op not in ('MAX', 'MINI'):
                define(True, op + 'A' + lane, special(code), 'ACC S T' + lane, True)
    for code, op in enumerate(('MULq MAXi MULi MINIi ADDq MADDq ADDi MADDi '
                               'SUBq MSUBq SUBi MSUBi ADD MADD MUL MAX '
                               'SUB MSUB OPMSUB MINI').split(), 28):
        scalar = op[-1] in 'iq'
        src = ' S ' + (op[-1].upper() if scalar else 'T')
        define(True, op, code, 'D' + src, True)
        if not op.startswith(('MAX', 'MINI')):
            acc = op[:-1] + 'A' + op[-1] if scalar else op + 'A'
            define(True, 'OPMULA' if op == 'OPMSUB' else acc,
                   special(code), 'ACC' + src, True)
    for i, op in enumerate('ITOF0 ITOF4 ITOF12 ITOF15 FTOI0 FTOI4 FTOI12 FTOI15'.split(), 16):
        define(True, op, special(i), 'T S', True)
    define(True, 'ABS', special(29), 'T S', True)
    define(True, 'CLIPw', special(31), 'S Tw', True)
    define(True, 'NOP', special(47))

    for code, fmt in {
        0: 'LQ T off(s)', 1: 'SQ S off(t)', 4: 'ILW t off(s)', 5: 'ISW t off(s)',
        8: 'IADDIU t s imm15', 9: 'ISUBIU t s imm15',
        16: 'FCEQ VI01 imm24', 17: 'FCSET imm24', 18: 'FCAND VI01 imm24',
        19: 'FCOR VI01 imm24', 20: 'FSEQ t imm12', 21: 'FSSET imm12',
        22: 'FSAND t imm12', 23: 'FSOR t imm12', 24: 'FMEQ t s',
        26: 'FMAND t s', 27: 'FMOR t s', 28: 'FCGET t',
        32: 'B target', 33: 'BAL t target', 36: 'JR s', 37: 'JALR t s',
        40: 'IBEQ t s target', 41: 'IBNE t s target', 44: 'IBLTZ s target',
        45: 'IBGTZ s target', 46: 'IBLEZ s target', 47: 'IBGEZ s target'
    }.items():
        op, args = fmt.split(' ', 1)
        define(False, op, code << 25, args, code < 8)
    for code, op in enumerate(('IADD', 'ISUB', 'IADDI', None, 'IAND', 'IOR'), 48):
        if op:
            define(False, op, 0x80000000 | code, 't s imm5' if code == 50 else 'd s t')
    for code, fmt in {
        0x30: 'MOVE. T S', 0x31: 'MR32. T S',
        0x34: 'LQI. T (s++)', 0x35: 'SQI. S (t++)',
        0x36: 'LQD. T (--s)', 0x37: 'SQD. S (--t)',
        0x38: 'DIV Q S* T*', 0x39: 'SQRT Q T*', 0x3a: 'RSQRT Q S* T*',
        0x3b: 'WAITQ', 0x3c: 'MTIR t S*', 0x3d: 'MFIR. T s',
        0x3e: 'ILWR. t (s)', 0x3f: 'ISWR. t (s)',
        0x40: 'RNEXT. T R', 0x41: 'RGET. T R', 0x42: 'RINIT R S*',
        0x43: 'RXOR R S*', 0x64: 'MFP. T P', 0x68: 'XTOP t',
        0x69: 'XITOP t', 0x6c: 'XGKICK s',
        0x70: 'ESADD. P S', 0x71: 'ERSADD. P S', 0x72: 'ELENG. P S',
        0x73: 'ERLENG. P S', 0x74: 'EATANxy. P S', 0x75: 'EATANxz. P S',
        0x76: 'ESUM. P S', 0x78: 'ESQRT P S*', 0x79: 'ERSQRT P S*',
        0x7a: 'ERCPR P S*', 0x7b: 'WAITP', 0x7c: 'ESIN P S*',
        0x7d: 'EATAN P S*', 0x7e: 'EEXP P S*'
    }.items():
        op, _, args = fmt.partition(' ')
        define(False, op.rstrip('.'), 0x80000000 | special(code), args, op.endswith('.'))
    LOWER['NOP'] = Form('NOP', 0x8000033c, (), False, 0)


make_tables()

# The vector EFU opcodes have an implicit source mask in dvp-as.
EFU_MASK = {'ESADD': 'xyz', 'ERSADD': 'xyz', 'ELENG': 'xyz', 'ERLENG': 'xyz',
            'EATANxy': 'xy', 'EATANxz': 'xz', 'ESUM': 'xyzw'}


def lookup(w, upper):
    if not upper and w == 0x8000033c:
        return LOWER['NOP']
    key = 0 if upper else w & 0xfe000000
    if upper or key == 0x80000000:
        key |= w & (2047 if w & 63 >= 60 else 63)
    form = (UDECODE if upper else LDECODE).get(key)
    if not form:
        raise ValueError(f"unknown {'upper' if upper else 'lower'} word 0x{w:08x}")
    return form


def operand(kind, w, target):
    if kind in MEMORY:
        reg = MEMORY[kind]
        return kind.replace(reg, operand(reg, w, target)).replace('off', str(signed(w, 11)))
    if kind != 'target' and kind[0] in 'DSTdst':
        r = kind[0].upper()
        vf = kind[0].isupper()
        n = w >> REG[r] & (31 if vf else 15)
        component = kind[1:]
        if component == '*':
            component = LANES[w >> (21 if r == 'S' else 23) & 3]
        return ('VF' if vf else 'VI') + f'{n:02d}' + component
    if kind == 'imm5':
        return str(signed(w >> 6, 5))
    if kind == 'imm15':
        return str((w >> 10 & 0x7800) | (w & 2047))
    if kind == 'imm12':
        return hex((w >> 10 & 2048) | (w & 2047))
    if kind == 'imm24':
        return f'0x{w & 0xffffff:06x}'
    if kind == 'target':
        return target if target is not None else str(signed(w, 11))
    return kind


def disasm(w, upper, target=None):
    form = lookup(w, upper)
    op = form.name
    if upper:
        flags = ''.join(f for i, f in enumerate(FLAGS) if w >> (31 - i) & 1)
        if flags:
            op += '[' + flags + ']'
    if form.mask:
        lanes = ''.join(c for i, c in enumerate(LANES) if w >> (24 - i) & 1) or 'none'
        if lanes != EFU_MASK.get(form.name):
            op += '.' + lanes
    args = ', '.join(operand(k, w, target) for k in form.args)
    return (op + ' ' + args).rstrip(), w & form.unused


def suffix(*words):
    return '  ;@bits ' + ', '.join(f'0x{w:08x}' for w in words) if any(words) else ''


def pair_text(lo, hi, target=None):
    a, h = disasm(hi, True)
    b, l = ('LOI ' + decimal(lo), 0) if hi >> 31 else disasm(lo, False, target)
    return f'{a:<40}  {b}' + suffix(l, h)


@lru_cache(4096)
def parse_operand(kind, token):
    if kind in MEMORY:
        reg = MEMORY[kind]
        pat = re.escape(kind).replace('off', r'([+-]?(?:0x[\da-f]+|\d+))').replace(reg, r'(vi\d+)')
        match = re.fullmatch(pat, token.lower())
        require(match, f'expected {kind}, got {token}')
        value = parse_operand(reg, match.groups()[-1])
        if kind.startswith('off'):
            value |= field(number(match[1]), 11, True)
        return value
    if kind != 'target' and kind[0] in 'DSTdst':
        vf = kind[0].isupper()
        match = re.fullmatch(('vf' if vf else 'vi') + r'(\d+)([xyzw]?)', token.lower())
        require(match, f'bad register {token}')
        r = kind[0].upper()
        result = field(int(match[1]), 5 if vf else 4) << REG[r]
        if kind.endswith('*'):
            require(match[2], f'missing component on {token}')
            result |= LANES.index(match[2]) << (21 if r == 'S' else 23)
        else:
            require(match[2] == kind[1:], f'wrong component on {token}')
        return result
    if kind == 'imm5':
        return field(number(token), 5, True) << 6
    if kind in ('imm12', 'imm15'):
        n = field(number(token), int(kind[3:]))
        return (n & 2047) | ((n & ~2047) << 10)
    if kind == 'imm24':
        return field(number(token), 24)
    require(token.upper() == kind, f'expected {kind}, got {token}')
    return 0


def split_args(s):
    return [x.strip() for x in s.split(',')] if s.strip() else []


def encode(text, upper, extra=0, pc=0, labels=None):
    parts = text.split(None, 1)
    require(parts, 'empty instruction')
    args = split_args(parts[1] if len(parts) > 1 else '')
    match = re.fullmatch(r'(\w+)(?:\[([IEMDT]+)\])?(?:\.(\w+))?', parts[0], re.I)
    require(match, 'bad mnemonic ' + parts[0])
    name, flags, mask = match.groups()
    form = (UPPER if upper else LOWER).get(name.upper())
    require(form, 'unknown instruction ' + name)
    require(not extra & ~form.unused, 'extra bits overlap instruction')
    word = form.base | extra
    if flags:
        require(upper and len(set(flags.upper())) == len(flags), 'bad issue flags')
        for flag in flags.upper():
            word |= 1 << (31 - FLAGS.index(flag))
    if form.mask:
        lanes = (mask or EFU_MASK.get(form.name, LANES)).lower()
        if lanes != 'none':
            require(lanes == ''.join(c for c in LANES if c in lanes), 'bad lane mask')
            for lane in lanes:
                word |= 1 << (24 - LANES.index(lane))
    else:
        require(not mask, f'{name} takes no mask')
    require(len(args) == len(form.args), f'{name} takes {len(form.args)} operands')
    for kind, token in zip(form.args, args):
        if kind == 'target':
            if labels is None or re.fullmatch(r'[+-]?(?:\d+|0x[\da-fA-F]+)', token):
                word |= field(number(token), 11, True)
            else:
                expr = re.fullmatch(r'([\w.$]+)([+-](?:0x[\da-fA-F]+|\d+))?', token)
                require(expr and expr[1] in labels, 'unknown branch label ' + token)
                delta = number(expr[2] or '0')
                require(delta % 8 == 0, 'unaligned VU target')
                word |= (labels[expr[1]] + delta // 8 - pc - 1) & 2047
        else:
            word |= parse_operand(kind, token)
    return word


def assemble_pair(line, pc=0, labels=None, extra=(0, 0)):
    require(len(extra) == 2, 'expected two residual fields')
    # Split at a lower mnemonic, independent of column alignment.
    pair = PAIR_SPLIT.split(line, maxsplit=1)
    require(len(pair) == 2, 'expected upper and lower instructions')
    hi = encode(pair[0], True, extra[1])
    if hi >> 31:
        args = pair[1].split()
        require(len(args) == 2 and args[0].upper() == 'LOI' and not extra[0], '[I] requires LOI')
        lo = bits32(args[1]) if args[1].lower().startswith('0x') else float_bits(args[1])
    else:
        lo = encode(pair[1], False, extra[0], pc, labels)
    return lo, hi


LOWER_NAMES = '|'.join(LOWER) + '|LOI'
PAIR_SPLIT = re.compile(r'\s+(?=(?:' + LOWER_NAMES + r')(?=\.|\s|$))', re.I)


# VIF and DMA use the same little-endian word order as the executable.
VIF = {
    0: 'VIFNOP', 1: 'STCYCL', 2: 'OFFSET', 3: 'BASE', 4: 'ITOP', 5: 'STMOD',
    6: 'MSKPATH3', 7: 'MARK', 16: 'FLUSHE', 17: 'FLUSH', 19: 'FLUSHA',
    20: 'MSCAL', 21: 'MSCALF', 23: 'MSCNT', 32: 'STMASK', 48: 'STROW',
    49: 'STCOL', 74: 'MPG', 80: 'DIRECT', 81: 'DIRECTHL'
}
VIF_CODE = {v: k for k, v in VIF.items()}
IMMEDIATE = {2: 10, 3: 10, 4: 10, 5: 2, 7: 16, 20: 16, 21: 16, 80: 16, 81: 16}
UNPACK = {0x60 + 4 * v + l: f'{shape}_{bits}'
          for v, shape in enumerate(('S', 'V2', 'V3', 'V4'))
          for l, bits in enumerate((32, 16, 8, 5)) if l != 3 or v == 3}
DMA = ('DMArefe', 'DMAcnt', 'DMAnext', 'DMAref', 'DMArefs', 'DMAcall', 'DMAret', 'DMAend')
DMA_CODE = {v.upper(): i for i, v in enumerate(DMA)}
ADDRESSED = (0, 2, 3, 4, 5)
GIF_MODES = ('PACKED', 'REGLIST', 'IMAGE', 'IMAGE2')
GIF_REGS = ('PRIM', 'RGBAQ', 'ST', 'UV', 'XYZF2', 'XYZ2', 'TEX0_1', 'TEX0_2',
            'CLAMP_1', 'CLAMP_2', 'XYZF', 'UNUSED11', 'XYZF3', 'XYZ3', 'A_D', 'NOP')


def count8(s):
    n = number(s)
    require(1 <= n <= 256, 'expected 1..256')
    return n & 255


def vif_text(w, payload=()):
    code = w >> 24 & 127
    flags = 'I' if w >> 31 else ''
    num = (w >> 16 & 255) or 256
    args = []
    used = 0xff000000
    if code >= 96:
        name = 'UNPACK'
        flags += ('M' if code & 16 else '') + ('R' if w & 0x8000 else '') + ('U' if w & 0x4000 else '')
        args = [UNPACK[code & ~16], str(w & 1023), str(num)]
        used |= 0xffc3ff
    else:
        name = VIF[code]
        if code in IMMEDIATE:
            mask = (1 << IMMEDIATE[code]) - 1
            args = [str(w & mask)]
            used |= mask
        elif code == 1:
            args = [str(w >> 8 & 255), str(w & 255)]
            used |= 65535
        elif code == 6:
            args = [str(w >> 15 & 1)]
            used |= 0x8000
        elif code == 74:
            args = [f'0x{w & 65535:03x}', str(num)]
            used |= 0xffffff
        elif code in (32, 48, 49):
            args = [f'0x{i:08x}' for i in payload]
    if flags:
        name += '[' + flags + ']'
    return (name + ' ' + ', '.join(args)).rstrip() + suffix(w & ~used)


def vif_words(name, flags, args):
    w = int('I' in flags) << 31
    require(set(flags) <= set('IMRU' if name == 'UNPACK' else 'I'), 'bad VIF flag')
    if name == 'UNPACK':
        fmt, addr, n = args
        formats = {v: k for k, v in UNPACK.items()}
        require(fmt.upper() in formats, 'bad UNPACK type')
        w |= (formats[fmt.upper()] | int('M' in flags) << 4) << 24
        w |= int('R' in flags) << 15 | int('U' in flags) << 14
        return [w | field(number(addr), 10) | count8(n) << 16]
    code = VIF_CODE[name]
    w |= code << 24
    if code in IMMEDIATE:
        val, = args
        w |= field(number(val), IMMEDIATE[code])
    elif code == 1:
        wl, cl = args
        w |= field(number(cl), 8) | field(number(wl), 8) << 8
    elif code == 6:
        bit, = args
        w |= field(number(bit), 1) << 15
    elif code == 74:
        addr, n = args
        w |= field(number(addr), 16) | count8(n) << 16
    elif code in (32, 48, 49):
        require(len(args) == (1 if code == 32 else 4), 'wrong VIF data length')
        return [w] + list(map(bits32, args))
    else:
        require(not args, name + ' takes no operands')
    return [w]


def dma_text(lo, hi, labels):
    code = lo >> 28 & 7
    name = DMA[code] + ('[I]' if lo >> 31 else '')
    args = [str(lo & 65535)]
    if code in ADDRESSED:
        args.append(labels.get(hi, f'0x{hi:08x}'))
    return name + ' ' + ', '.join(args) + suffix(lo & 0xfff0000, 0 if code in ADDRESSED else hi)


def gif_text(a, b, c, d):
    # NREG=0 denotes sixteen register descriptors, in low-nibble-first order.
    n = b >> 28 or 16
    regs = c | d << 32
    names = [GIF_REGS[regs >> (4 * j) & 15] for j in range(n)]
    tail = regs & ~((1 << (4 * n)) - 1)
    parts = []
    if b & 0x4000:
        parts.append(f'prim=0x{b >> 15 & 2047:03x}')
    parts.extend(('regs={' + ','.join(names) + '}', f'nloop={a & 32767}'))
    if a & 0x8000:
        parts.append('eop')
    return ('GIF' + GIF_MODES[b >> 26 & 3].lower() + ' ' + ', '.join(parts)
            + suffix(a & 0xffff0000, b & 0x3fff, tail & 0xffffffff, tail >> 32))


def gif_words(mode, args):
    spec = re.fullmatch(r'(?:prim=([^,]+),)?regs=\{([^}]+)\},nloop=([^,]+)(,eop)?',
                        ','.join(args), re.I)
    require(spec, 'expected [prim=...,] regs={...}, nloop=... [, eop]')
    prim, regs, loops, eop = spec.groups()
    names = split_args(regs)
    require(1 <= len(names) <= 16, 'expected 1..16 GIF registers')
    a = field(number(loops), 15) | int(bool(eop)) << 15
    b = (1 << 14 | field(number(prim), 11) << 15) if prim else 0
    b |= GIF_MODES.index(mode.upper()) << 26 | (len(names) & 15) << 28
    regs = sum(GIF_REGS.index(name.upper()) << (4 * i) for i, name in enumerate(names))
    return [a, b, regs & 0xffffffff, regs >> 32]


def packet(op, args, addresses):
    name, sep, flags = op.upper().partition('[')
    if sep:
        require(flags.endswith(']'), 'unclosed flags')
        flags = flags[:-1]
    if name in DMA_CODE:
        code = DMA_CODE[name]
        require(flags in ('', 'I'), 'bad DMA flag')
        require(len(args) == 1 + (code in ADDRESSED), 'wrong DMA operands')
        lo = (int(bool(flags)) << 31) | code << 28 | field(number(args[0]), 16)
        return [lo, addresses(args[1]) if code in ADDRESSED else 0]
    if name in VIF_CODE or name == 'UNPACK':
        return vif_words(name, flags, args)
    require(not flags, 'unexpected flags')
    if name.startswith('GIF') and name[3:] in GIF_MODES:
        return gif_words(name[3:], args)
    if name in ('.WORD', '.FLOAT'):
        require(args, 'missing data')
        return list(map(addresses if name == '.WORD' else float_bits, args))
    raise ValueError('unknown directive ' + op)


def statements(path):
    for lineno, raw in enumerate(path.read_text(encoding='utf-8-sig').splitlines(), 1):
        body, _, comment = raw.partition(';')
        line = body.strip()
        comment = comment.strip()
        if not line and comment.startswith('@base '):
            line, comment = comment, ''
        if line:
            yield f'{path.name}:{lineno}', line, comment


def source_paths(folder):
    paths = sorted(p for p in Path(folder).iterdir() if p.suffix.lower() in ('.vsm', '.dsm'))
    require(paths, 'no .dsm or .vsm files')
    return paths


def reservation(line, comment):
    require(line.lower().startswith('.space '), '@open requires .space')
    size = number(line.split()[1])
    name, address, reason = [s.strip() for s in comment[6:].split(',', 2)]
    require(0 < size <= 0x1000000 and name and reason, 'bad open range')
    return name, bits32(address), size, reason


END_BLOCKS = {'.ENDMPG': 'MPG', '.ENDUNPACK': 'UNPACK', '.ENDDIRECT': 'DIRECT',
              '.ENDDMADATA': 'DMA', '.ENDGIF': 'GIF'}


def finish_transfer(data, block, start, args):
    """Fill dvp-as's '*' count from the payload between the delimiters."""
    size = len(data) - start - 4
    if block == 'MPG':
        require(size % 8 == 0 and 8 <= size <= 2048, 'bad MPG size')
        if args[-1] != '*':
            require(number(args[-1]) * 8 == size, 'wrong MPG length')
    if args[-1] != '*':
        return
    if block == 'MPG':
        count = size // 8
    else:
        # All auto-sized UNPACKs in these sources use CL=WL and V4_32.
        require(block == 'UNPACK' and args[0].upper() == 'V4_32' and size % 16 == 0,
                'automatic UNPACK length requires V4_32')
        count = size // 16
    data[start + 2] = count8(str(count))


def assemble(folder, expected_base=None, expected_section=None):
    """Resolve forward branches and DMA relocations after laying out each file."""
    data = bytearray()
    holes = []
    origin = 0
    locations = []
    for path in source_paths(folder):
        where = path.name
        labels, addresses, fixups, blocks = {}, {}, [], []
        pc = None
        start = len(data)
        section = '.vutext'
        alignment = 1
        try:
            for where, line, comment in statements(path):
                offset = len(data)
                if line.endswith(':'):
                    label = line[:-1]
                    require(re.fullmatch(r'[\w.$]+', label), 'bad label')
                    require(label not in addresses, 'duplicate label ' + label)
                    addresses[label] = origin + offset
                    if pc is not None:
                        labels[label] = pc
                    continue
                parts = line.split(None, 1)
                op = parts[0].upper()
                name = op.partition('[')[0]
                if op in END_BLOCKS:
                    require(len(parts) == 1 and blocks and blocks[-1][0] == END_BLOCKS[op],
                            'unmatched ' + op)
                    block, at, args = blocks.pop()
                    if block in ('MPG', 'UNPACK'):
                        finish_transfer(data, block, at, args)
                    if block == 'MPG':
                        pc = None
                    continue
                extra = None
                if comment.startswith('@bits'):
                    extra = tuple(map(bits32, split_args(comment[5:])))
                if pc is not None:
                    if op == '.SPACE':
                        require(number(parts[1]) == 8, 'expected one zero pair')
                    else:
                        fixups.append((where, offset, line, pc, extra or (0, 0)))
                    data.extend(bytes(8))
                    locations.append((offset, where))
                    pc += 1
                    continue

                args = split_args(parts[1] if len(parts) > 1 else '')
                if op == '@BASE':
                    require(not data and len(args) == 1, 'misplaced @base')
                    origin = bits32(args[0])
                    require(expected_base is None or origin == expected_base, 'wrong @base')
                    continue
                if op == '.DATA':
                    # A whole object in .vudata has the same flat layout as .vutext.
                    require(not args and not blocks and offset == start and section == '.vutext',
                            'misplaced .data')
                    section = '.vudata'
                    continue
                if op == '.SPACE':
                    if comment.startswith('@open '):
                        ident, addr, size, reason = reservation(line, comment)
                        require(addr == origin + offset == addresses.get(ident),
                                'bad @open address or label')
                        holes.append((offset, size, ident, reason))
                    else:
                        size = number(args[0])
                    require(len(args) == 1 and 0 < size <= 0x1000000, 'bad .space size')
                    data.extend(bytes(size))
                    locations.append((offset, where))
                    continue

                # A DMA or GIF tag begins on a qword. MPG and DIRECT align
                # the first byte *after* the VIF word, inserting VIFNOPs.
                block = None
                if name in DMA_CODE:
                    block = 'DMA'
                elif name.startswith('GIF'):
                    block = 'GIF'
                elif name in ('MPG', 'UNPACK', 'DIRECT', 'DIRECTHL'):
                    block = 'DIRECT' if name == 'DIRECTHL' else name
                if block:
                    align = {'DMA': 16, 'GIF': 16, 'MPG': 8, 'DIRECT': 16, 'UNPACK': 1}[block]
                    alignment = max(alignment, align)
                    skip = 4 if block in ('MPG', 'DIRECT') else 0
                    data.extend(bytes((start - offset - skip) % align))
                    offset = len(data)
                    blocks.append((block, offset, args))
                    if block == 'MPG':
                        pc = number(args[0])
                    if block in ('MPG', 'UNPACK') and args[-1] == '*':
                        args = args[:-1] + ['256']  # placeholder until the end directive

                def ref(token):
                    if re.match(r'[a-zA-Z_.$]', token):
                        return 0
                    return bits32(token)

                words = packet(op, args, ref)
                if name in DMA_CODE or op == '.WORD':
                    for j, arg in enumerate(args):
                        if re.match(r'[a-zA-Z_.$]', arg):
                            fixups.append((where, offset + 4 * j, arg, None, None))
                if extra is not None:
                    require(len(extra) == len(words), 'wrong number of residual words')
                    words = [x | y for x, y in zip(words, extra)]
                data.extend(struct.pack(f'<{len(words)}I', *words))
                locations.append((offset, where))

            require(not blocks, 'missing end directive')
            require(expected_section is None or section == expected_section,
                    f'expected {expected_section}, got {section}')
            data.extend(bytes((start - len(data)) % alignment))
            for where, offset, text, pc, extra in fixups:
                if pc is None:
                    require(text in addresses, 'unknown address ' + text)
                    struct.pack_into('<I', data, offset, addresses[text])
                else:
                    struct.pack_into('<II', data, offset, *assemble_pair(text, pc, labels, extra))
        except (ValueError, IndexError, OverflowError, struct.error) as exc:
            raise ValueError(f'{where}: {exc}') from exc
    return data, holes, locations


# ELF32 and the DVP linker tables
@dataclass(frozen=True)
class Chunk:
    start: int
    pc: int
    count: int
    section: str

    @property
    def end(self):
        return self.start + self.count * 8


def string(data, index):
    return data[index:data.index(b'\0', index)].decode('ascii')


class ELF32:
    """Section indices matter for REL records and local section symbols."""
    def __init__(self, path):
        blob = self.blob = Path(path).read_bytes()
        require(blob[:6] == b'\x7fELF\x01\x01', 'expected little-endian ELF32')
        self.kind, self.machine = struct.unpack_from('<HH', blob, 16)
        pos, stride, count, shstr = struct.unpack_from('<I10x3H', blob, 32)
        self.headers = [struct.unpack_from('<10I', blob, pos + i * stride) for i in range(count)]
        names = self.contents(self.headers[shstr])
        self.names = [string(names, h[0]) for h in self.headers]
        self.sections = dict(zip(self.names, self.headers))

    def contents(self, h):
        data = self.blob[h[4]:h[4] + h[5]]
        require(len(data) == h[5], 'truncated ELF section')
        return data

    def section(self, name):
        return self.contents(self.sections[name])

    def symbols(self):
        sym = self.sections['.symtab']
        names = self.contents(self.headers[sym[6]])
        for k, addr, size, info, other, index in struct.iter_unpack('<IIIBBH', self.contents(sym)):
            yield string(names, k), addr, info, index

    def external(self, name):
        matches = [(addr, info >> 4) for n, addr, info, index in self.symbols()
                   if index and n == name]
        values = {addr for addr, binding in matches if binding in (1, 2)}
        if not values:
            values = {addr for addr, _ in matches}
        require(len(values) == 1, f'unresolved or ambiguous game symbol {name}')
        return values.pop()


class Image:
    def __init__(self, path):
        self.elf = ELF32(path)
        headers, sections = self.elf.headers, self.elf.sections
        contents = self.elf.contents
        text = sections.get('.vutext')
        self.section = '.vutext' if text and text[5] else '.vudata'
        vu = sections[self.section]
        self.base = vu[3]
        self.data = contents(vu)
        require(self.data, 'empty VU sections')
        self.names = defaultdict(list)
        self.markers = defaultdict(set)
        self.objects = {0}
        if '.symtab' in sections:
            sym = sections['.symtab']
            strings = contents(headers[sym[6]])
            for k, addr, size, info, other, index in struct.iter_unpack('<IIIBBH', contents(sym)):
                off = addr - self.base
                if not 0 <= off <= len(self.data) or not index or not k:
                    continue
                name = string(strings, k)
                # Older linkers put even VU labels in section 1. Use the
                # address interval, excluding unrelated symbols at its ends.
                if (off == len(self.data) and index != headers.index(vu)
                        and not name.startswith(('__' + self.section[1:], '_$'))):
                    continue
                if off == 0 and name.startswith('__libupd_'):
                    continue
                marker = re.fullmatch(r'\.(dma|vif|vu|gif)\.(\d+)', name)
                if marker:
                    self.markers[marker[1]].add(off)
                    if marker[1] in ('dma', 'gif') and marker[2] == '1':
                        self.objects.add(off)
                elif name and not name.startswith('.') and name not in self.names[off]:
                    self.names[off].append(name)

        # Linked overlay sections can have identical names and merged sizes.
        # Each table row still points just past an independent MPG command.
        self.chunks = []
        strings = sections['.DVP.ovlystrtab']
        last = 0
        sizes = defaultdict(int)
        for k, addr, vma in struct.iter_unpack('<III', contents(sections['.DVP.ovlytab'])):
            section = string(contents(strings), k - strings[3])
            off = addr - self.base
            require(last + 4 <= off <= len(self.data) and off % 8 == 0, 'invalid overlay position')
            w = self.word(off - 4)
            require(w >> 24 & 127 == 74 and vma == (w & 65535) * 8,
                    f'MPG disagrees with overlay at +0x{off:x}')
            location = section.split('..')[1].split('.')[0]
            require(location == 'unknvma' or int(location, 0) == vma, 'bad overlay VMA')
            chunk = Chunk(off, vma // 8, w >> 16 & 255 or 256, section)
            last = chunk.end
            require(last <= len(self.data), 'truncated overlay')
            sizes[section] += chunk.count * 8
            self.chunks.append(chunk)
        for section, size in sizes.items():
            # In one image the linker incremented two numeric section IDs
            # without updating ovlystrtab. Match by size, VMA and ordinal.
            if section not in sections:
                parts = section.split('.')
                parts[-3] = str(int(parts[-3]) + 1)
                section = '.'.join(parts)
            require(section in sections and sections[section][5] == size,
                    f'overlay length mismatch in {section}')
        self.starts = {chunk.start: chunk for chunk in self.chunks}
        self.boundaries = {off for c in self.chunks for off in range(c.start, c.end + 1, 8)}
        for off, names in self.names.items():
            if any(n.startswith('_$') for n in names):
                require(off in self.boundaries, f'VU symbol off instruction boundary at +0x{off:x}')
        require(self.markers['vu'] <= self.boundaries, 'misplaced .vu marker')
        self.descriptors = set()
        self.raw = {}
        self.holes = {}
        self.classify()
        if self.section == '.vudata' and '.symtab' not in sections:
            self.project_labels(Path(path))
        self.branches = self.branch_labels()

    def project_labels(self, path):
        # The European Bust-A-Move ELF is stripped. Its project map also
        # includes unrelated EE variables, so accept only micro labels and
        # DMA entry points. Packet layout never depends on this file.
        table = path.parent.parent / 'config' / 'symbols.csv'
        if path.parent.name != 'orig' or not table.is_file():
            return
        with table.open(encoding='utf-8-sig', newline='') as stream:
            for row in csv.DictReader(stream):
                off = int(row['address'], 0) - self.base
                name = row['name']
                if (off in self.boundaries and re.fullmatch(r'_\$\w+', name) or
                        off in self.markers['dma'] and re.fullmatch(r'\w+', name)):
                    self.names[off].append(name)

    def word(self, off):
        return struct.unpack_from('<I', self.data, off)[0]

    def classify(self):
        # When local symbols are stripped, infer CNT/END envelopes by QWC.
        # One linker instead put a C {pointer, size, 0, 0} before each stream.
        if not self.markers['dma']:
            for c in self.chunks:
                if c.pc:
                    continue
                start = c.start - 24
                if start >= 0 and self.word(start) == self.base + start + 16:
                    self.descriptors.add(start)
                else:
                    start = next(pos for pos in (c.start - 16, c.start - 24)
                                 if pos >= 0 and pos % 16 == 0 and self.word(pos) >> 28 == 1)
                    end = start + (1 + (self.word(start) & 65535)) * 16
                    require(self.word(end) == 0x70000000, 'missing DMAend')
                    self.markers['dma'].update((start, end))
                    # An initial CNT can set up VIF before the CNT with
                    # the first MPG. Its QWC must lead exactly to that tag.
                    if start and self.word(0) == (0x10000000 | (start // 16 - 1)):
                        self.markers['dma'].add(0)
                        start = 0
                if c.section.endswith('.0'):
                    self.objects.add(start)

        # Symbols that introduce a raw parameter template outside a VIF transfer.
        for off, names in list(self.names.items()):
            if 'gRdr_ShapeData' in names and off not in self.markers['dma']:
                self.raw[off] = min(p for p in self.markers['dma'] if p > off)
            if 'VU1_DMA_ConstData' in names:
                self.raw[off] = off + 8
            if any('SpriteTag' in n for n in names):
                self.markers['gif'].add(off)
            if 'My_cube_start' in names:
                self.markers['gif'].add(off + 16)
            if 'DMA_VU1UNIFY' in names:
                self.markers['gif'].add(self.chunks[-1].end + 20)
        assets = {'efe_tex': 'effects texture and palette',
                  'loadleaf_tex': 'loading leaf texture and palette',
                  'map_tex': 'compressed map artwork',
                  'moji_tex': 'font texture and palette'}
        found = sorted((off, n) for off, names in self.names.items() for n in names if n in assets)
        for i, (off, n) in enumerate(found):
            end = found[i + 1][0] if i + 1 < len(found) else len(self.data)
            self.holes[off] = (n, end - off, assets[n])
        if found:
            self.objects.add(found[0][0])
        self.objects = sorted(self.objects)

    def branch_labels(self):
        result = {}
        groups = []
        for c in self.chunks:
            if not groups or c.pc != groups[-1][-1].pc + groups[-1][-1].count:
                groups.append([])
            groups[-1].append(c)
        for group in groups:
            positions = {}
            targets = {}
            for c in group:
                for j in range(c.count + 1):
                    pc = c.pc + j
                    off = c.start + j * 8
                    # A symbol at the previous MPG end can name the next PC.
                    for label in self.names.get(off, ()):
                        if label.startswith('_$'):
                            targets[pc] = label
                    positions[pc] = off
            for c in group:
                for j in range(c.count):
                    off = c.start + j * 8
                    lo, hi = struct.unpack_from('<II', self.data, off)
                    if not hi >> 31 and lo >> 25 in BRANCHES:
                        pc = (c.pc + j + 1 + signed(lo, 11)) & 2047
                        require(pc in positions, f'branch outside upload at +0x{off:x}')
                        if pc not in targets:
                            label = f'L_{pc:03X}'
                            targets[pc] = label
                            self.names[positions[pc]].append(label)
                        result[off] = targets[pc]
        return result


def data_text(words, floats=False):
    # Show mixed vectors of small integers as words. Preserve signed zero
    # and use a decimal spelling only when every float survives conversion.
    if all((w & 0x7fffffff) == 0 or 0x00800000 <= (w & 0x7fffffff) < 0x7f800000
           for w in words) and (floats or any(0x30000000 <= (w & 0x7fffffff) < 0x50000000
                                             for w in words)):
        return '.float ' + ', '.join(map(decimal, words))
    return '.word  ' + ', '.join(f'0x{w:08x}' for w in words)


def lines(image, begin, end):
    """Walk VIF packets between verified MPG spans. UNPACK lengths here
    are in V4_32 qwords, the only payload format used by these images.
    """
    data = image.data
    markers = image.markers
    addresses = {image.base + x: names[0] for x, names in image.names.items()
                 if begin <= x < end and names}
    off = begin
    raw_end = 0
    force_float = False
    # The EE fills these named fields via float pointers. Their default
    # value is often an entire vector or matrix of positive zeroes.
    float_fields = ('_RGB', '_Fog', 'LightVec', 'CameraPos', 'CameraVect',
                    'CameraMat', 'ShapeMat', 'ShapeToWorld', 'ScreenVect',
                    'DvalVect', 'MatricesData', '_Tint', 'atrix')
    labels = set()

    def names_at(pos, vu_only=None):
        for label in image.names.get(pos, ()):
            # The end PC can share an EE address with a new object's start.
            micro = label.startswith(('_$', 'L_'))
            if vu_only is not None and micro != vu_only:
                continue
            at_end = micro or label == 'MPGend'
            if (pos == end and end != len(data) and not at_end or
                    pos == begin and begin and at_end):
                continue
            require(label not in labels, 'duplicate symbol ' + label)
            labels.add(label)
            yield label + ':'
            if label.startswith('_$'):
                yield label[2:] + ':'

    if begin == 0:
        yield f'    ;@base 0x{image.base:08x}'
    if image.section == '.vudata':
        yield '    .data'
    transfer = None
    gif_end = dma_end = None
    while True:
        if gif_end is not None and off >= gif_end:
            require(off == gif_end, 'GIF payload crossed a boundary')
            yield '    .EndGIF'
            gif_end = None
        if transfer and off == raw_end:
            yield '    .End' + transfer
            transfer = None
        if off == dma_end:
            yield '    .EndDmaData'
            dma_end = None
        if off == end:
            break
        if off in image.names or off in markers['dma']:
            yield ''
        if off in image.starts:
            c = image.starts[off]
            for pos in range(off, c.end, 8):
                if pos != off and pos in image.names:
                    yield ''
                yield from names_at(pos)
                lo, hi = struct.unpack_from('<II', data, pos)
                target = image.branches.get(pos)
                if target and target.startswith('_$'):
                    target = target[2:]
                if target:
                    # Spell out wraparound so dvp-as sees a signed 11-bit distance.
                    dest = c.pc + (pos - off) // 8 + 1 + signed(lo, 11)
                    if dest < 0:
                        target += '-0x4000'
                    elif dest >= 2048:
                        target += '+0x4000'
                if not lo and not hi:
                    yield '    .space 8  ; Zero pair (ADDx and LQ, both masks empty)'
                else:
                    yield '    ' + pair_text(lo, hi, target)
            off = c.end
            yield from names_at(off, True)
            yield '    .EndMPG'
            continue
        yield from names_at(off, False)
        if off in image.holes:
            name, size, description = image.holes[off]
            if name not in labels:
                yield name + ':'
            yield f'    .space {size}  ;@open {name}, 0x{image.base + off:08x}, {description}'
            off += size
            continue
        if off in image.raw:
            raw_end = image.raw[off]
        if off in image.descriptors:
            yield f'    .word MPGstart, {image.word(off + 4)}, 0, 0'
            off += 16
        elif off in markers['dma']:
            require(dma_end is None, 'nested DMA packets')
            dma_end = off + 16 * (1 + (image.word(off) & 65535))
            yield '    ' + dma_text(*struct.unpack_from('<II', data, off), addresses)
            off += 8
        elif off in markers['gif']:
            words = struct.unpack_from('<4I', data, off)
            text = gif_text(*words)
            if off % 16:
                # Lowrider uploads this single template at an unaligned
                # address. GIFpacked would insert four bytes before it.
                yield '    ' + data_text(words) + '  ; ' + text
            else:
                yield '    ' + text
                loops, registers = words[0] & 32767, words[1] >> 28 or 16
                gif_end = min(raw_end, off + 16 * (1 + loops * registers))
            off += 16
        elif off < raw_end:
            if off in image.names:
                force_float = any(any(key in name for key in float_fields)
                                  for name in image.names[off])
            n = min(4, (raw_end - off) // 4)
            for j in range(1, n):
                if off + j * 4 in image.names:
                    n = j
                    break
            words = struct.unpack_from(f'<{n}I', data, off)
            yield '    ' + data_text(words, force_float)
            off += n * 4
        else:
            w = image.word(off)
            code = w >> 24 & 127
            n = {32: 1, 48: 4, 49: 4}.get(code, 0)
            if code == 74:
                require(off + 4 in image.starts, 'MPG missing from overlay table')
                yield ''
                yield '    ; ' + image.starts[off + 4].section
            text = vif_text(w, struct.unpack_from(f'<{n}I', data, off + 4))
            if (code == 74 or code >= 96) and (w >> 16 & 255) == 0:
                text = text[:-3] + '*  ; 256 ' + ('pairs' if code == 74 else 'vectors')
            yield '    ' + text
            off += (n + 1) * 4
            force_float = False
            if code >= 96:
                require(code & 15 == 12, 'unsupported input stream packing')
                transfer = 'UNPACK'
                raw_end = off + (w >> 16 & 255 or 256) * 16
                force_float = 'VU1_DMA_ConstData' in image.names.get(off - 16, ())
            elif code in (80, 81):
                transfer = 'DIRECT'
                raw_end = off + (w & 65535 or 65536) * 16
    require(off == end and raw_end <= end and dma_end is None and gif_end is None,
            'object boundary inside packet')
    yield from names_at(end, False)


def objects(image):
    for i, start in enumerate(image.objects):
        stop = image.objects[i + 1] if i + 1 < len(image.objects) else len(image.data)
        names = [n for x in sorted(image.names) if start <= x < stop
                 for n in image.names[x] if not n.startswith(('_', 'L_')) and n != 'MPGend']
        name = next((n for n in names if n.endswith('Prog')), None)
        if not name:
            name = names[0] if names else f'upload_{start:05x}'
        yield f'{i:02d}_{name}.dsm', start, stop


def extract(exe, folder):
    image = Image(exe)
    folder = Path(folder)
    folder.mkdir(parents=True, exist_ok=True)
    for name, start, stop in objects(image):
        header = [f'; {image.section} +0x{start:05x}..+0x{stop:05x}  ({stop - start} bytes)',
                  '; EE addresses are bytes. MPG and branch addresses count instruction pairs.',
                  '; Inside MPG, _$name is the EE label and name is the VU branch target.']
        path = folder / name
        path.write_text('\n'.join(header + list(lines(image, start, stop))) + '\n', encoding='utf8')


def link_object(obj, image, start):
    """Link Sony's relocatable object at its EE address, without assembling
    any source statements. REL addends are stored in the target words.
    """
    require((obj.kind, obj.machine) == (1, 8), 'expected MIPS relocatable ELF')
    sections = obj.sections
    if image.section == '.vudata':
        require(not sections['.vutext'][5], 'expected .data for a .vudata upload')
    text_base = image.base + start
    align = max(1, sections['.vudata'][8])
    data_base = text_base + sections['.vutext'][5]
    if sections['.vudata'][5]:
        data_base += -data_base % align
    bases = {'.vutext': text_base, '.vudata': data_base, '.DVP.ovlystrtab': 0}
    symbols = list(obj.symbols())

    def resolve(sym):
        name, value, _, index = sym
        if index == 0:
            return image.elf.external(name)
        if index == 0xfff1:  # SHN_ABS
            return value
        sec = obj.names[index]
        if sec.startswith('.DVP.overlay.'):
            return value  # dvp-as stores a VU byte address here
        require(sec in bases, 'unsupported relocation against ' + sec)
        return bases[sec] + value

    def relocated(section):
        data = bytearray(obj.section(section))
        rel_name = '.rel' + section
        require('.rela' + section not in sections, 'unsupported RELA for ' + section)
        if rel_name not in sections:
            return data
        rel = sections[rel_name]
        require(rel[1] == 9 and obj.names[rel[7]] == section and obj.names[rel[6]] == '.symtab',
                'bad relocation header for ' + section)
        for off, info in struct.iter_unpack('<II', obj.contents(rel)):
            kind = info & 255
            require(kind in (2, 121), f'unsupported relocation {kind} at {section}+{off:#x}')
            addend, = struct.unpack_from('<I', data, off)
            address = resolve(symbols[info >> 8])
            if kind == 121:  # DMA tag address, with SPR in bit 31
                address += addend & 0x7fffffff
                require(address % 16 == 0, 'unaligned DMA address')
                value = field(address, 31) | (addend & 0x80000000)
            else:  # R_MIPS_32, including the two pointers in each overlay row
                value = (address + addend) & 0xffffffff
            struct.pack_into('<I', data, off, value)
        return data

    data = relocated('.vutext')
    data.extend(bytes(data_base - text_base - len(data)))
    data.extend(relocated('.vudata'))
    labels = {}
    for sym in symbols:
        name, _, _, index = sym
        if name and 0 < index < len(obj.names) and obj.names[index] in ('.vutext', '.vudata'):
            labels[name] = resolve(sym) - text_base

    # Section type 0x7ffff421 describes a VU address interval. The SDK
    # repeats a fill byte (often zero) for the entire interval. The table
    # points to the actual MPG payload in the upload stream. Never append the fill.
    strings = obj.section('.DVP.ovlystrtab')
    overlays = {n for n in sections if n.startswith('.DVP.overlay.')}
    uploads = []
    for key, address, vma in struct.iter_unpack('<III', relocated('.DVP.ovlytab')):
        name = string(strings, key)
        require(name in overlays, 'invalid or duplicate overlay ' + name)
        overlays.remove(name)
        body = relocated(name)
        off = address - text_base
        require(4 <= off and off + len(body) <= len(data), 'overlay outside upload stream')
        placeholder = sections[name][1] == 0x7ffff421 and body == body[:1] * len(body)
        require(placeholder or body == data[off:off + len(body)], 'overlay content mismatch')
        uploads.append((start + off, vma, len(body)))
    require(not overlays, 'overlay missing from object table')
    return data, labels, uploads


def object_metadata(source, image, start, data, labels):
    """Only the fixed comments add information to the Sony object. Use
    object symbols, never the Python encoder, to locate their bytes.
    """
    holes = []
    gif_tags = {off for name, off in labels.items() if name.startswith('.gif.')}
    previous = None
    for where, line, comment in statements(source):
        if line.startswith('@base '):
            require(start == 0 and bits32(line.split()[1]) == image.base, 'wrong @base')
        if comment.startswith('@open '):
            name, addr, size, reason = reservation(line, comment)
            pos = addr - image.base
            require(image.holes.get(pos, ())[:2] == (name, size), 'unrecognized open range ' + name)
            off = pos - start
            require(labels.get(name) == off and 0 <= off <= len(data) - size
                    and not any(data[off:off + size]), f'{where}: bad reservation {name}')
            holes.append((pos, size, name, reason))
        if comment.startswith('@bits'):
            off = labels.get(previous)
            require(line.upper().startswith('GIFPACKED ') and off in gif_tags,
                    f'{where}: @bits must follow a labeled GIF tag')
            extra = tuple(map(bits32, split_args(comment[5:])))
            require(len(extra) == 4 and extra[:2] == (0, 0), f'{where}: expected GIF spare bits')
            head, regs = struct.unpack_from('<QQ', data, off)
            unused = extra[2] | extra[3] << 32
            shift = 4 * (head >> 60 or 16)
            require(unused & ((1 << shift) - 1) == 0, f'{where}: @bits covers live registers')
            struct.pack_into('<Q', data, off + 8, regs | unused)
        previous = line[:-1] if line.endswith(':') else None
    return holes


def verify(exe, folder, assembler):
    image = Image(exe)
    actual = bytearray()
    holes, locations, uploads = [], [], []
    sources = source_paths(folder)
    with tempfile.TemporaryDirectory(dir=Path.cwd()) as tmp:
        for i, source in enumerate(sources):
            obj = Path(tmp) / f'{i}.o'
            result = subprocess.run([assembler, '-o', obj, source], stdout=subprocess.PIPE,
                                    stderr=subprocess.STDOUT, text=True, errors='replace')
            if result.stdout:
                print(result.stdout.rstrip(), file=sys.stderr)
            require(result.returncode == 0, f'{source.name}: assembler exited {result.returncode}')
            start = len(actual)
            locations.append((start, source.name))
            try:
                data, labels, rows = link_object(ELF32(obj), image, start)
                holes.extend(object_metadata(source, image, start, data, labels))
            except (ValueError, IndexError, KeyError, struct.error) as exc:
                raise ValueError(f'{source.name}: {exc}') from exc
            actual.extend(data)
            uploads.extend(rows)
    expected = [(c.start, c.pc * 8, c.count * 8) for c in image.chunks]
    if uploads != expected:
        for i in range(max(len(uploads), len(expected))):
            if expected[i:i+1] != uploads[i:i+1]:
                print(f'overlay {i} (EE offset, VU address, size): '
                      f'expected {expected[i:i+1]}, got {uploads[i:i+1]}')
                break
    if compare(image, actual, holes, locations, uploads == expected):
        return 1
    print(f'Verified {len(sources)} Sony objects and {len(uploads)} uploads')
    return 0


def check(exe, folder):
    image = Image(exe)
    return compare(image, *assemble(folder, image.base, image.section))


def compare(image, actual, holes, locations, overlays_match=True):
    expected = image.data
    # Leave holes untouched in both buffers. Only visit bytes belonging
    # to assembled statements, even when an omitted asset is very large.
    spans = []
    pos = 0
    shared = min(len(actual), len(expected))
    for start, size, name, reason in holes:
        require(pos <= start and start + size <= shared, 'overlapping or truncated open range')
        require(image.holes.get(start, ())[:2] == (name, size), f'unrecognized open range {name}')
        print(f'left open {name} at 0x{image.base + start:08x}, {size} bytes ({reason})')
        spans.append((pos, start))
        pos = start + size
    require({h[0] for h in holes} == set(image.holes), 'missing external data reservation')
    spans.append((pos, shared))

    changed = abs(len(actual) - len(expected))
    if changed:
        print(f'length differs: expected {len(expected)}, got {len(actual)}')
    cursor = shown = 0
    for begin, end in spans:
        for i in range(begin, end):
            if expected[i] == actual[i]:
                continue
            changed += 1
            if shown >= 16:
                continue
            while cursor + 1 < len(locations) and locations[cursor + 1][0] <= i:
                cursor += 1
            print(f'{locations[cursor][1]}: {image.section}+0x{i:05x} (0x{image.base+i:08x}) '
                  f'expected {expected[i]:02x}, got {actual[i]:02x}')
            shown += 1
    if changed:
        print(f"{changed} differing byte{'s' if changed != 1 else ''}")
        return 1
    if not overlays_match:
        return 1
    checked = sum(end - begin for begin, end in spans)
    print(f'OK: {checked} bytes checked, {len(expected) - checked} left open')
    return 0


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = parser.add_subparsers(dest='action', required=True)
    for verb in ('extract', 'build', 'check', 'verify'):
        command = sub.add_parser(verb)
        if verb != 'build':
            command.add_argument('exe', type=Path)
        command.add_argument('folder', type=Path)
        if verb == 'build':
            command.add_argument('out', type=Path)
        elif verb == 'verify':
            command.add_argument('assembler', type=Path)
    args = parser.parse_args(argv)
    try:
        if args.action == 'verify':
            return verify(args.exe, args.folder, args.assembler)
        if args.action == 'check':
            return check(args.exe, args.folder)
        if args.action == 'extract':
            extract(args.exe, args.folder)
        else:
            data, holes, _ = assemble(args.folder)
            args.out.write_bytes(data)
            for start, size, name, reason in holes:
                print(f'left open {name} at +0x{start:x}, {size} bytes (zero-filled)')
    except (ValueError, OSError, IndexError, KeyError, struct.error, StopIteration) as exc:
        print(f'vu: {exc}', file=sys.stderr)
        return 1
    return 0


if __name__ == '__main__':
    sys.exit(main())
