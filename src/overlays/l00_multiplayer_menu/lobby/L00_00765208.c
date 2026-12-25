#include "common.h"

// Reset: +0x0 to -1, +0x24 and the bytes +0x28..+0x2D to 0.

typedef struct Type1 {
    s32 f0;
    char _p4[0x24 - 0x4];
    s32 f24;
    u8 f28;
    u8 f29;
    u8 f2A;
    u8 f2B;
    u8 f2C;
    u8 f2D;
} Type1;

/* Resets the account object: id -1, the word at 0x24 and the wait flags at 0x28 to 0x2D cleared. */
Type1 *func_L00_00765208(Type1 *account) {
    account->f24 = 0;
    account->f0 = -1;
    account->f28 = 0;
    account->f29 = 0;
    account->f2A = 0;
    account->f2B = 0;
    account->f2C = 0;
    account->f2D = 0;
    return account;
}
