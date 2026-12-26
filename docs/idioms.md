# What this compiler makes of C++, and how to read it back

The compiler is SN's GCC 2.95.3 (build 114), C++, `-G0 -fno-exceptions -fconserve-space -mvu0-use-vf0-vf31`, `-O0` for 35 files with functions and `-O2` for 152 (`config/files.csv`).

- **Sections 1 to 4** come from the American build of the game, which has the same compiler: small functions, each spelling beside the others; compared were the instructions and where each jump leads.
- **A function's name in brackets** means that the line was found in that function of the American build, which matches with it. Here the function may have changed.
- Section 5 is how to read the original without records of lines and variables.
- Section 6 is **carried over** from XGRA, the same compiler for C, with `-G8` and `-ffast-math`. It names what to try first, and nothing in it was tested here.
- "The records" and "the lines" are the American build's debug info; this executable has none. `python tools/show.py -s NAME` shows them.

"Same" means the same instructions and registers. In the tables, `=` joins spellings that are the same, and `|` separates those that differ. Registers are written without `$`.

## 1. C++: spellings that make no difference

At `-O0` and at `-O2` alike. The code can't tell them apart, so AGENTS.md decides which one stands in `src/`.

| what | the same |
|---|---|
| member | `m_a` = `this->m_a` = `(*this).m_a` |
| call | `p->f()` = `(*p).f()`; a static method: `Obj::Count()` = `p->Count()` = `gObj.Count()` |
| static member | `Obj::s_n` = `p->s_n` |
| operator | `v[1]` = `v.operator[](1)` |
| constructor | `m_n = 1;` in the body = `: m_n(1)`; with and without `: Base()`. Six mixtures of both: one code. The records differ |
| object | `Base o;` = `Base o = Base();` |
| cast | `(int) f` = `int(f)` = `static_cast<int>(f)` = no cast; `(int *) p` = `reinterpret_cast<int *>(p)` |
| parameter | `Obj &o` = `const Obj &o` = `Obj *o` = `const Obj *o`: only the mangled name tells |
| pointer | `!p` = `p == NULL`; `p->m_p = NULL` = `(int *) 0`; `const V *` = `V *` for a local |
| `bool` value | `return a == 1;` = `? true : false` = `(bool) (a == 1)`; `b = true` = `b = 1`; `if (b)` = `if (b != false)` |
| `bool` from an int | `return a;` = `a != 0` = `!!a` = `(bool) a`: `sltu v0,zero,a0` |
| enumeration | the constant = its number = the number with a cast; `(KIND) a` = `KIND(a)` |
| default argument | written = left out |
| declaration | `int k = a;` = `int k(a);` = `int k; k = a;`; in the middle of a block = at its top; `for (int i = 0;` = `int i; for (i = 0;` |
| prototype | `f()` = `f(void)` |
| conditions | `if (a && b)` = `if (a) { if (b) { ... } }` without an `else` |
| loops | `for (o = p; o; o = o->m_next)` = `while (o)` with the step written last; `i++` = `++i` = `i += 1` as a step. The lines tell `for` from `while`: the step of a `for` has the line of its head |
| nothing at all | `{ }`, `a;`, `p->m_a;` and an unused `int k;` leave no instruction, so no comparison can show that they were there |

## 2. C++: spellings that differ

| code | source |
|---|---|
| `lw t,N(obj); lh d,8k(t); lw f,8k+4(t); addu a0,obj,d; jalr f` | a virtual call, `p->Draw()`. An entry has 8 bytes: what to add to `this`, and the function |
| `jal Draw__3Obji` on an object whose class has the function as virtual | the object is a variable, `gObj.Draw()`, or the class is named, `p->Obj::Draw()` |
| `beqz p`, then the table's destructor entry with `li a1,3` | `delete p;`: it tests `p` itself. At `-O0` a written `if (p)` in front shows as a second test |
| a direct `jal _$_3Obj` with `li a1,2` | the end of a local object's life. Nothing is written for it |
| `la v0,_vt$3Obj; sw` behind the call of the base's constructor | every constructor of a class with virtual functions. Nothing is written for it |
| `xori; sltu` for a value | `return a == 1;` |
| `li 1; bne; ...` for the same at `-O0` | `if (a == 1) { return true; } return false;`. At `-O2` the two are the same |
| `li v1,1; bne b,v1` | `if (b == true)`. `if (b)` is one `beqz` |
| `xori v,1` alone | `b = !b`. With a `sltu v0,zero,v` behind it, `b ^= 1`; `b ? false : true` has a branch at `-O0` and `sltu v,v,1` at `-O2` |
| `sltu` behind the load of a `bool` that goes to an int | `n = b ? 1 : 0` at `-O2` (a branch at `-O0`). `n = b` only copies |
| `sltu; sltu; and` | `b1 & b2` on two `bool`s. `b1 && b2` branches |
| `ldl/ldr; sdl/sdr` | a structure of floats copied with `=` (one aligned to 8 would need only `ld/sd`; not compiled). Member by member gives `lwc1`/`lw` pairs; a vector's loop, four stores and `a = b = c` all differ |
| at `-O0` one more load of a pointer that lies on the stack | a local reference or pointer to the object. At `-O2` it is the same as the direct access |
| at `-O0` `li v0,5; sw`, and later `addu v0,v1,5` | `const int k = 5;`. With `int k = 5;` each use loads it, and a plain 5 has no store. `const int k = a;` and `int k = a;` differ as well. At `-O2` all of them are the same |
| `V v = makev(); gV = v;` against `gV = makev();` | the same at `-O0`, not at `-O2` |

**Class data.** Each class with virtual functions has a table `_vt$3Obj`, and `__tf3Obj` and `__ti3Obj` for its type information. A static object with a constructor has `_GLOBAL_$I$...` and `_GLOBAL_$D$...`. All of these come from the compiler.
`const` objects stand in `.rodata`; `const char *x[]` is a table that isn't `const` and stands in `.data`. At `-O2` a `const` number that nothing reads vanishes, also from the symbols.

## 3. Without optimisation (`-O0`)

| code | source |
|---|---|
| `lw v0,x; andi v1,v0,1; beqz v1` | `if (x % 2)`; `x & 1` has the two registers the other way round. The same with `bnez` for `x % 2 == 0` and `(x & 1) == 0` |
| `xori v0,v1,1; andi v1,v0,1; beqz` | `!(x & 1)`. At `-O2`, too |
| `sra 31; srl 31; addu; sra; sll; subu; li 1; bne` | `x % 2 == 1` |
| `li v1,-16; and` against `lui 0xffff; ori 0xfff0; and` | `& ~0xF` = `& -16` against `& 0xFFFFFFF0`. At `-O2`, too |
| `slt v1,v0,0; beqz` | `x <= -1`; `x < 0` is one `bgez`. At `-O2` both are `bgez` |
| one more load of the pointer in front of `lw; addu 1; sw` | `p->m_a++;`. `p->m_a += 1;` hasn't got it. On a global they are the same |
| `sra 31; srl 31; addu; sra 1` against one `sra 1` | `x / 2` against `x >> 1`. At `-O2`, too |
| `mult v0,v1,v0` against `mult v0,v0,v1` | `a * (b + 1)` against `(b + 1) * a`: the operands stand as written. At `-O2` they are the same |
| the registers of an `addu` the other way round | the sum the other way round. In navi_character_list `sel + count / 2` matches inside a `?:`, `count / 2 + sel` doesn't. In a plain assignment, `s = b / 2 + s`, the two were the same |
| `div.s` | a written division. Against `-O2`: `/ 2.0f` becomes `* 0.5f` there, `/ 5.0f` stays a `div.s` |
| `fptodp; dpmul; dptofp` | a constant without its `f`: `x * 0.5`. At `-O2`, too |
| `c.le.s; bc1t` | `if (!(a <= b))`; `if (a > b)` is `c.lt.s; bc1f`. At `-O2`, too |
| `bnez x,on; b end; on:` | `if (!x) { return; }`; `if (x) { ... }` is one `beqz` over the block. At `-O2` they are the same |
| two `b` in a row behind an arm that returns | `return a; } else {`: the `else` leaves its own jump |
| a loop's head: test, `b out`; its end: step, `b` back | `for`, or `while` with the step written last: see section 1 |
| two `b` at the head of a loop, one of them into it | `while (1)`. `for (;;)` has only the jump back; with `if (a) { break; }` at its end it is the same as `do { ... } while (!a);` |
| a loop's body ends in two jumps, back and out | `do { ... } while (1);` |
| a value kept in `v0` over several compares, with an `slt` between | `switch`. An if chain loads the variable each time |
| a jump more at the end of a `switch` | `default: break;` |
| `b; nop; b; nop` in front of the epilogue | the end of any function that returns nothing. NOTES.md, "More about `-O0`", has the exception |
| `li v1,-2` against `lui 0xffff; ori 0xfffe` | `~1` against `~1u`. At `-O2`, too |
| a jump over statements, without a test | a condition that is constant, `if (0)` or `if (type & 0)`: the two are the same (find_distancing) |
| jumps in a `switch` that nothing reaches | `case -6: break; case -7: break;`: the cases go to one place, and the `break;`s of the others stay (InsertCombo) |
| a first arm with nothing in it that jumps to the end of a loop | `if (a) { continue; }` and a plain `if` behind it. Try it before an empty branch (New_Process_Background) |
| `beqz; nop; b; nop` over a call of `__assert` | the C library's `assert`: `c ? (void) 0 : __assert(__FILE__, 110, "c");`. No empty branch (PS2_ScreenCapture) |
| a loop that ends in a test of two conditions and a jump back, all of it on one line | `do { ... } while (!a && !b);`, not a `break` in a `for (;;)` |
| other instructions than ours for `t * 3` | `t += t + t;` or `(t << 1) + (t << 2)`, as written (pxAnimate.cpp) |
| the low word of a `long` is loaded for an index or an `int` argument | `selected[i]`, `f(i)` with a `long i`. No cast (vers_func) |
| `lbu; lbu; dsll; or; andi` | a member of a packed structure, `p->biBitCount` |
| a call, `beqz v0` to the next instruction | `if (f(x)) { }` with nothing under it. navi_character_list has four, and it matches with them. In the American build 4 of the 820 unoptimised functions have a branch to the next instruction |

**What leaves code at `-O0` and nothing at `-O2`:** `if (a) { }`, `if (0) { ... }`, `do { ... } while (0)`, `p->m = p->m;` and `int k = a;` without a use. So a match proves such a form in an unoptimised file, and proves nothing about it in an optimised one.

`vec4 v = {0.0f, 0.0f, 0.0f, 0.0f};` is one `sq` of zero, four assignments are four `sw`, `{1.0f, 2.0f, 3.0f, 4.0f}` four `li.s; s.s`, and `memset` a call: at both levels.

## 4. Optimised (`-O2`)

- **The same here, though not at `-O0`:** `if (!p) { return; } x();` = `if (p) { x(); }`; `for (;;)` = `while (1)` = `do { } while (1)`, with a `break` in it; `else` behind a `return` or not; `p->m++` = `+= 1`; `x % 2` = `x & 1` as a test; `* (b + 1)` in either order; `const` numbers;
  a local reference or pointer to the object; `s >= n ? s - n : s + n` = the same as `if`/`else`; a `switch` with and without `default: break;`.
- **Different at both levels:** `return a ? 1 : 2;` is `li 2; li 1; movz`, the form with two `return`s `li 1; li 2; movn`. `return a && b;` isn't the form with `if`. A `switch` isn't an if chain. `if (a == b) { b1 = true; } else { b1 = false; }` branches, `b1 = a == b;` doesn't.
- **Order of float operations:** without `-ffast-math`, `x * 0.05f * (20.0f - y)` keeps its order, and `x * (0.05f * (20.0f - y))` is other code. So write constants and brackets as the instructions have them. (XGRA was compiled with the flag, which regroups them.)
- `x < 0.0f ? -x : x` stores always; `if (x < 0.0f) { x = -x; }` stores in the branch.

### What single statements look like (from functions that match)

**Conditions and branches**

- `(x & 1) == 0` is `andi; bnez`, `!(x & 1)` is `xori; andi; beqz` (Array_GetNewMember). `if (!(a >= b))` on floats gives `c.le; bc1t`, `if (b > a)` `c.lt; bc1f`.
- When only two loads have changed places, turn the comparison around: `x > y` and `y < x` load in the order written (ReadIPUHeader).
- `sltu v,b,a; bnez` behind `if (a == b) { } else if` is `a <= b`, `sltu v,a,b; beqz` is `a < b` (CheckForRoundEnd).
- One `sltiu` for a range is `x >= 0 && x <= 2` in brackets of its own; without them, after another `&&`, there are two branches (Hide_Unhide_Extras_Objects).
- `x = a; if (b) { x = c; }` is `beqz b; lw x,a; lw x,c`. With both arms, `bnel` stands for `if (!b) { x = a; } else { x = c; }` and `beql` for `if (b)`. The first two instructions tell the three apart.
- `li 1; movn` is `flag = x ? 0 : 1;`, `sltiu` is `if (x) { flag = 0; } else { flag = 1; }` (UpdateSuperBar4). `movn a2,v1,v0` with `move a2,zero` in front is `if (p != X) { a = p; } else { a = NULL; }` (MEFile::GetUserDataCount).
- `x--; if (x == 0 && p) { ... } if (x == 0) { ... }`: the first branch jumps over the second test. With `if (--x == 0 && p)` it goes to it (FX_BASTION_GameTaskUpdate).
- `beql` over a condition to the last branch of a chain: the second test begins with the same condition, `else if (p && a)`, `else if (p && b)` (MEFile::GetVertex).
- `addiu v,x,-1; sltiu v,168` in front of a jump table whose first entry leads to the end: a `case 1: break;` (Do_Triggers). `beq x,1; slti x,2; bnez` for the values 0 and 1: there is a third `case` that only breaks (Position_Camera2).
- A jump table where ours compares: five ranges make a table, and cases that do what `default` does were listed (get_wall_reaction_type). When its jumps all go to the end, each case has its own `return` (check_perimeter2).
- A jump table whose entries all lead to the end but the last: the other cases have lost their code. The compiler makes a table only when the range is at most ten times the number of cases, and counts neighbours that do the same as one (FXGambit_ProcessDefault).

**Equal ends, and returns**

- Equal statements at the end of two arms become one copy, with the line of the last arm. Written once behind the `if`, other constants leave the loop around it, and other registers are saved. The line of an arm's `b` is that of its last statement, also when its instruction has moved
  into a delay slot. So a `b` whose line lies far behind the arm's own code means that the statements stood in both arms (InitWideScreenObjects, CheckPointsToLine).
- The last arm of a chain merges its last instruction with those of the others, an inner one doesn't. Equal ends that stay separate tell which arm stood last (UpdatePadInfo).
- `if (!p) { return NULL; }` at the top puts `move v0,zero` at the end of the function; `if (p) { ...; return p; } return NULL;` puts it behind the test (StartObjectMindControl).
- `move v0,v1` in front of the first load of the epilogue: a second `return val;` stood at the end of an arm (get_angle; 18 of 141 instructions).
- A loop entered by a jump to a call at its end is `p = f(); while (p) { ...; p = f(); }`: the two calls were merged (EffectSystem_DestroyEffect).
- A loop whose test isn't copied to its end leaves with `break;`, not `return;` (Particle_Destroy_Generator).

**Loops**

- A counter that goes down to 0 though the source counts up: the compiler turns `for (i = 0; i < n; i++)` round when only the number of rounds matters (check_throw). A loop written downwards has other registers.
- `lui; addiu` of an address one element further on in the loop's head, and the counter from 0: `for (i = 0; i < 2; i++) { f(&G_Objects[i + 1]); }`, not a loop from 1 (Draw_All).
- `if (i == 0)` in a loop over `p = &table[i + 1]` becomes a compare of two pointers. With `for (i = 1; ...)` and `i == 1` the counter stays (Position_Camera).
- What leaves a loop depends on the number of its instructions before dead code goes. An index form has more of them than a pointer that moves on (InitialiseControllers).
- The order of `i++` and `p++` in the first loop that moves two variables shows in the order of values hoisted much later (CheckObjectLineOfSight).
- `while (*REG & 0x100);` with a lone semicolon has no copy of its test in front of the loop, with `{ }` it has.

**Locals that leave no record**

- `T *p = (T *) member;` behind `member = call();`, a pointer to an element, `&table[i]`, set in front of a loop, and the result of a call that is compared right away: the code goes on with the first register. An address worked out early, or one that is loaded once where ours loads it twice, is such a
  local (TextureManager.cpp, FX_ParticlesUpdate, DisplayTransitionInfo). The other way round, `T *p = call(); member = p;` has a record.
- A result passed on through a local, `p = f(a); g(p, q);`, differs from `g(f(a), q)`: arguments are worked out from the last to the first, and what stands in the call mixes with the other loads (videoDecFlush; 40 of 74 instructions).
- A sum of floats that goes into an argument as an `int`: `iPos_x = (int) (a + b);` as a statement of its own (Do_Practice_Options).
- `int k = p->n & 0x7F;` at a declaration is worked out in front of the first call; the same as an argument at its call (viBufRestartDMA). Members of a parameter that are loaded in front of the first call are such declarations.
- When a loop behind other loops differs in its registers alone, try the values in the declarations, `int i = 0;`, against `for (i = 0; ...)`.
- A structure in a register has a record only as `T x = f();`. As `T x; x = f();` it has none (DustSystem::TriggerDust).
- A local at the same place of the stack as an array of a block in front of it was declared behind that block. At `-O0`, too: Render3DFont doesn't match with all its locals at the top.
- Only the places of hoisted values on the stack differ: a statement is missing that left nothing, for example a value at a declaration (Spline_TimeTranslateGS).

**Arithmetic**

- One formula, or two statements: `shock = damage - 2000; shock = shock * 70 / 18000 + 180;` puts the quotient's `mflo; addiu` behind the loads of the call's other arguments, and `f(shock > 250 ? 250 : shock)` as an argument gives `li 250; slti; movn` in the call's delay slot. With the whole formula in one statement, or the limit in an `if`, the call stands twice or in another order (func_0013D280).
- Products and sums keep their order: `a * (b * sizeof(T))`, `a * b * sizeof(T)` and `b * sizeof(T) * a` differ in the operands of `mult`; `(start + used - 1 + n) % n` is `addiu -1; addu`, `(start + used + n - 1) % n` `addu; addiu -1` (viBufAddDMA).
- `a - (b - 2)` and `a + 2 - b` are exchanged by the compiler; `a - b + 2` stays (playback_combo). `x += 6 - i;` is `addiu v,x,6; subu x,v,i`, `x = x + 6 - i;` isn't (Do_Practice_Options). `-2 - x` is `li -2; subu`, `-x - 2` `negu; addiu`.
- `-(a * f(x)) >> 16` is `mult; negu; sra`, `-a * f(x) >> 16` puts the `negu` in front of the call (hit_distancing).
- `x * 2.0f` is `add.s x,x`; a division by a power of two is a `mul.s` with the reciprocal. `y + -1000.0f` is `add.s` with -1000, `y - 1000.0f` a `sub.s` (Nightcrawler_Bamf). `neg.s; neg.s; sub.s` is `m1 * -1.0f - m2 * -1.0f` (Intersect_Lines).
- `lh; andi; sra` is `(x & 0xFF00) >> 8`, `lhu; srl` `(x >> 8) & 0xFF`, `lhu; sll 16; sra 24` `x >> 8` on a `short` (InitPlayer1Character).
- `bne` with two `lbu` is `flag = a ^ b; if (!flag)` on two `char`s; `a == b` loads with `lb` (AdjustReactionDirection).
- `lbu; sll 24; sra 24` where a `char` is read, or `ld; dsll32; dsra32` where a `long` goes to an `int`: the variable is `volatile` (Memcard.cpp). So are two stores in the order of the lines where ours are exchanged, and an empty slot behind `jr` (the player of Sony's sample).

**Assignments and data**

- One value for several: `a = b = c = d = v;` stores the first, then the last to the second (Physics_Final_Arena_Setup). With two, `a = b = v;` stores a, then b.
- `sq zero` to 16 bytes is `{ 0.0f, 0.0f, 0.0f, 0.0f }` or 0 for a member of 128 bits (TR_Set_Trail).
- `memcpy` of a matrix is `lq; sq` where both sides are known to be aligned to 16, for a global by its declaration, `__attribute__((aligned(16)))`. Otherwise it is `ldl/ldr; sdl/sdr`.
- `p = (int *) s; *p++ = first;` and `*p++` in the loop gives other registers than `s->first = ...; p = (int *) &s->second;` (MEFile::ExpandVariableData).
- `(char *) &p[n + 1]` is `sll; addiu 4; addu`, `(char *) p + (n + 1) * sizeof(int)` `addiu 1; sll; addu` (Tweak.cpp).
- `printf("%d", n++)` has a `move` between load and `addiu`, `++n` hasn't (movie).
- Two flags of a structure whose alignment is 16 are tested together, `ld; ori; dsll32; and`, and two neighbouring chars with one `lhu`: `(p->flags & A) || (p->flags & B)` and `!p->a && !p->b` as written. No assembly (CheckObjectLineOfSight).
- A table with a variable in it is filled by `__static_initialization_and_destruction_0`: such an element is built on the stack and copied, the constant ones are copied from `.rodata`. In the source it is a plain table (fe_spr_lst.cpp). `static const float LOG_2 = logf(2.0f);` is a global that is
  loaded once and kept over calls.
- The compiler forgets the constants that it knows after every 1,000 instructions, thrown away ones included. In a long function the places where they are loaded again count the statements (Init_moves_to_anims).

**Dead code that leaves a trace**

- An `if` at the end of a computation that nobody uses leaves its comparison, `c.lt.s` without a branch (Uncollide). A dead load, or the constant of a test without the test, is what stays of an arm that set two or more locals (Do_Triggers).
- `pextlw; pextlw; pcpyld; qmtc2 t0,vfN` and `vsub`, `vmul`, `vmulx` with changing registers: the compiler's own vectors of 16 bytes, `VU_VECTOR`, with the inline functions of `src/PS2/Maths/ps2vector.h` (CheckObjectLineOfSight). As a parameter such a vector fills one register (func_0015EC50).
- `addiu v0,c,1; move t3,v0` at the top of a loop and `move c,t3` at its end: gcse's work for `c++` when `c + 1` is needed above. It puts the copy at the end of the block of the first `c + 1`; a copy that stands early shows that something ended the block there (CheckObjectLineOfSight).
- Every instruction is there, but values stand in other registers or stack slots: gcse numbers them from a table whose size depends on the number of instructions before the optimisation. Look for statements that disappear, such as start values (Spline_TimeTranslateGS).
- An address or a product that is worked out a second time behind a test, though the first one is still in its register: something of another type stands between the two, a copy as `char` or `short` (func_00164A98). With an `int` the compiler sees one expression.
- An address that is worked out, and nothing is loaded from it: a load whose value nobody reads (Do_Practice_Toggle_Confirm).
- NOTES.md, "Accepted forms", lists where such a trace had to be filled with a guess.

## 5. What tells the source when there are no records

- **The American function beside ours,** `python tools/show.py NAME`: what both have keeps her statements, lines and locals. Only what differs has to be found.
- **Stack slots at `-O0`** are given out in the order of the declarations, and that of a block is free again behind its brace. So the slots tell how many locals there are, of what size, and in which order they were declared.
- **A new local for something that was written out:** a value that is worked out at the head and used under a condition further down (AnimationMovementBodge in STUBS.cpp: `object2_p`).
- **Another parameter:** an argument register that is read before anything writes it, and callers that set it. `show.py` can't show it by itself, because it goes by the prototypes. A function that only hands its parameters on has no instruction for a new one: look at its callers (pxSoundInitialise).
- **Line numbers** in asserts and memory calls are arguments. The distance between two of them is the number of lines between them in this release's source.
- **A menu line** at `-O0`: `MENU_LINE` leaves the whole pattern (a colour, the ">", sprintf, PrintString, line++) at one place.
- **The constants of a file** stand in the order of its functions: a text that comes too early or too late means a function at the wrong place. Texts that no code reads are there, too (`path3.h`, `PxDebug.h`, PrintStoryInfo).
- **A constant that is moved out of a loop and then loaded again inside,** or more addresses in saved registers than seem to be needed: the compiler's, from `-mvu0-use-vf0-vf31`. Write the plain loop (check_throw, InitialiseControllers).
- **A guard `lw; addiu 1; sw; bne` in a static initialiser** is the compiler's, from `-fconserve-space`: nothing is written for it.
- **An index times an odd number** (`x*92`) is an element of that size. When the number isn't the American one, the structure has changed.
- **Asserts:** the text of an assert is the original's condition, letter by letter, and its names are the original's.

## 6. Carried over from XGRA (not tested here)

From `docs/idioms.md` of XGRA (USA), `-O2`, and of its prototype, `-O0`. The function names there are that game's, so they are left out. What depends on `$gp` (`-G8`) or on `-ffast-math` is left out as well. Before you rely on a row, compile it.

### At `-O0`

| code | source |
|---|---|
| `y + z` is worked out in a register other than the product's | `x * (y + z)`, not `(y + z) * x` |
| `lui 0xffff; ori; addu` for a small distance back | an index: `p[-2]`. `p - 48` on a byte pointer gives one `addiu` |
| a value of 1 or 0 made by a jump, right before the end | `return a <= b;` |
| a lone nop where an `if` ends | a label of the source stands right behind the `if` |
| `mfc1; move` before a small integer | a cast to that type, `(unsigned char) f`. `(int) f` leaves out the move |
| `jal memset` and single stores for a local array | an initialiser in which most of the listed elements are zero |
| the offset of an array element is added last | the element's type is aligned |
| two jumps before a block, one to it and one past it, and no condition | `if (0) { } else { ... }`: see AGENTS.md, "Forms that need a decision" |

### At `-O2`

- A block without variables in the records is a local that the compiler removed. An inlined function is a block with its parameters.
- A `static` that the code no longer uses still has a record. It belongs into the function.
- **Comparisons:** `if (d > max) { continue; }` and a nested `if` use different compares. `if (!(a < b))` may be an `else` whose first arm lost its code.
- `time = n + time % n;` and the same in two statements add in another order. `slt` between an unsigned and an `int`: one side has a cast.
- A chain of ORs takes its constant where the source has it.
- **Equal ends of two arms are merged after scheduling.** Signs that a statement stood in both arms: code behind the `if` doesn't mix with it, or a member is stored and loaded again in the next instruction.
- `if (x >= 10 && x <= 25) { return true; } return false;` is `li 1; sltu; movn`, `return x >= 10 && x <= 25;` a `sltiu`.
- `beq 1; bnez end` in place of `beqz; beq 1`: a third `case` with only `break`.
- A pointer to the element, `p = &table[n]; p->a = ...`, and `table[n].a = ...` differ in the register that a loop's address gets.
- What the loop optimiser moves out of a loop depends on the size of the loop before dead code is gone.
- A local that only holds a constant, or a copy of a global's address, leaves no record and can still exchange two saved registers.
- Stack slots of a block's locals are free again at the end of the enclosing braces: a frame that is 16 bytes too large or too small can be that.
