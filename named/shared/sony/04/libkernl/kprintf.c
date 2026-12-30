/* kprintf.c. Serial and DECI2 console output. */
#include "kprintf.h"
#include "ee_regs.h"
#define DOUBLE_BIAS 1023
#define FRACTION_BITS 52
#define HIDDEN_BIT (1UL << FRACTION_BITS)
#define DECIMAL_SCALE 1000000.0

static void serialPutchar(int ch);
static int count = 0;
static char linebuf[LINE_SIZE];
static OutputChar _putchar = serialPutchar;

/* Wait for space in the serial transmitter and send a character. */
static int kputchar(int ch)
{
    while (SIO_ISR & SIO_TX_FULL) {
    }
    SIO_TXFIFO = ch;
    return ch;
}

/* Buffer DECI2 output until a newline or the line limit is reached. */
static void deci2Putchar(int ch)
{
    if (count >= LINE_SIZE - 2) {
        count = 0;
        linebuf[LINE_SIZE - 1] = 0;
        kputs(linebuf);
    }
    if (ch == '\n') {
        linebuf[count++] = ch;
        linebuf[count] = 0;
        count = 0;
        kputs(linebuf);
    } else {
        linebuf[count++] = ch;
    }
}

/* Translate LF to CR/LF for the serial console. */
static void serialPutchar(int ch)
{
    if (ch == '\n') {
        kputchar('\r');
        kputchar('\n');
    } else {
        kputchar(ch);
    }
}

/* Extract the significand and round when both low guard bits are set. */
static int ftoi(u_long bits)
{
    long shift = (bits << 1) >> 53;
    shift -= DOUBLE_BIAS + FRACTION_BITS;
    if (shift < -53) return 0;
    if (shift > 12) return 9999;
    bits = (bits << 12) >> 12;
    bits |= HIDDEN_BIT;
    if (shift < 0) {
        shift = -shift;
        bits >>= shift - 2;
        if ((bits & 3) == 3) {
            bits = (bits >> 2) + 1;
        } else {
            bits >>= 2;
        }
    } else {
        bits <<= shift;
    }
    return bits;
}

/* Scale a nonzero number to one decimal mantissa and print its exponent. */
static void printfloat(double value)
{
    int exp = 0;
    if (value < 0.0) {
        value = 0.0 - value;
        _putchar('-');
    }
    if (value < 0.1) {
        while (value < 0.1) {
            value *= 10.0;
            --exp;
        }
    } else if (value >= 1.0) {
        while (value >= 1.0) {
            value /= 10.0;
            ++exp;
        }
    }
    {
        int digits = ftoi(value * DECIMAL_SCALE);
        kprintf("0.%d", digits);
    }
    if (exp >= 0) {
        kprintf("e+%d", exp);
    } else {
        kprintf("e%d", exp);
    }
}

#define GET_NUMBER(type, short_type, long_type) \
    (length == 'l' ? NEXT_ARG(args, long_type) : \
     length == 'h' ? NEXT_ARG(args, short_type) : NEXT_ARG(args, type))

/* Process the kernel's small format language with interrupts masked. */
void _printf(const char *format, PrintArgs args)
{
    char number[NUMBER_SIZE];
    char *p;
    int intr = DIntr();
    while (*format) {
        char *pad = 0;
        int length = 0;
        if (*format == '%') {
            for (;;) {
                switch (*++format) {
                case '0': {
                    int width = format[1] - '0';
                    if ((u_char)width < 10) {
                        ++format;
                        if ((u_int)(format[1] - '0') < 10) {
                            ++format;
                            width = width * 10 + (*format - '0');
                            if (width >= NUMBER_SIZE) width = NUMBER_SIZE - 1;
                        }
                        pad = &number[NUMBER_SIZE - 1 - width];
                        while (width > 0) {
                            number[NUMBER_SIZE - 1 - width--] = '0';
                        }
                    }
                    continue;
                }
                case 'l':
                    length = 'l';
                    continue;
                case 'h':
                    length = 'h';
                    continue;
                case 'o': {
                    u_long value = GET_NUMBER(u_int, u_short, u_long);
                    p = &number[NUMBER_SIZE - 1];
                    *p = 0;
                    if (!value) {
                        *--p = '0';
                    } else {
                        while (value) {
                            *--p = '0' + (value & 7);
                            value >>= 3;
                        }
                    }
                    if (pad && pad < p) p = pad;
                    while (*p) _putchar(*p++);
                    break;
                }
                case 'x': {
                    u_long value = GET_NUMBER(u_int, u_short, u_long);
                    p = &number[NUMBER_SIZE - 1];
                    *p = 0;
                    if (!value) {
                        *--p = '0';
                    } else {
                        while (value) {
                            u_long digit = value & 15;
                            *--p = digit < 10 ? '0' + digit : 'a' + digit - 10;
                            value >>= 4;
                        }
                    }
                    if (pad && pad < p) p = pad;
                    while (*p) _putchar(*p++);
                    break;
                }
                case 'd': {
                    long value = GET_NUMBER(int, short, long);
                    p = &number[NUMBER_SIZE - 1];
                    *p = 0;
                    if (!value) {
                        *--p = '0';
                    } else {
                        if (value < 0) {
                            value = -value;
                            _putchar('-');
                        }
                        while (value) {
                            *--p = '0' + value % 10;
                            value /= 10;
                        }
                    }
                    if (pad && pad < p) p = pad;
                    while (*p) _putchar(*p++);
                    break;
                }
                case 'u': {
                    u_long value = GET_NUMBER(u_int, u_short, u_long);
                    p = &number[NUMBER_SIZE - 1];
                    *p = 0;
                    if (!value) {
                        *--p = '0';
                    } else {
                        while (value) {
                            *--p = '0' + value % 10;
                            value /= 10;
                        }
                    }
                    if (pad && pad < p) p = pad;
                    while (*p) _putchar(*p++);
                    break;
                }
                case 'e':
                case 'f': {
                    float value = NEXT_ARG(args, double);
                    if (value == 0.0f) {
                        _putchar('0');
                    } else {
                        printfloat(value);
                    }
                    break;
                }
                case 's': {
                    char *str = NEXT_ARG(args, char *);
                    if (!*str) {
                        _putchar('(');
                        _putchar('n');
                        _putchar('u');
                        _putchar('l');
                        _putchar('l');
                        _putchar(')');
                    } else {
                        p = str;
                        while (*p) _putchar(*p++);
                    }
                    break;
                }
                case 'c': {
                    long value = NEXT_ARG(args, char);
                    _putchar(value);
                    break;
                }
                default:
                    break;
                }
                break;
            }
        } else {
            _putchar(*format);
        }
        ++format;
    }
    if (intr) EIntr();
}

/* Format to the current console. */
void kprintf(const char *format, ...)
{
    PrintArgs args = PRINT_ARGS(format);
    _printf(format, args);
}

/* Temporarily direct formatted console output to DECI2. */
void scePrintf(const char *format, ...)
{
    OutputChar saved = _putchar;
    PrintArgs args = PRINT_ARGS(format);
    _putchar = deci2Putchar;
    _printf(format, args);
    _putchar = saved;
}
