#ifndef EE_H
#define EE_H
typedef unsigned char u_char;
typedef unsigned short u_short;
typedef unsigned int u_int;
typedef unsigned long u_long;
typedef unsigned int u_long128 __attribute__((mode(TI)));
#define REG32(addr) (*(u_int *)(addr))
#define REG64(addr) (*(u_long *)(addr))
/* EE memory ordering instruction for device operations. */
#define SYNC() __asm__("sync" : : : "memory")

/* Quadword union from the game's types.h. */
typedef union {
    u_long128 q;
    u_long l[2];
    u_int i[4];
    u_short s[8];
    u_char c[16];
} QWORD;

int printf(const char *, ...);
#endif
