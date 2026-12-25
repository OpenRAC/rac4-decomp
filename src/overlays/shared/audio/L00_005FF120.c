#include "common.h"

typedef struct Type1 {
    char p0[0x3C];
    s16 pending;
    s16 pending_param;
    char p40[0x48 - 0x40];
    s16 current;
    char p4A[0x4E - 0x4A];
    s16 f4E;
    char p50[0xC6 - 0x50];
    s16 fC6;
} Type1;

extern Type1 D_00206948[];

/* Requests a new value for the first record of D_00206948: does nothing if it is already current
   with none pending, sets it at once when +0x4E and +0xC6 are 0, else stores it and the second
   argument as pending. The low-byte mask runs on the first argument in both branches. */
void func_L00_005FF120(s32 id, s32 param) {
    if (D_00206948[0].current == id && D_00206948[0].pending == -1) {
        return;
    }
    if (id != -1) {
        id &= 0xFF;
    }
    if (param != -1) {
        id &= 0xFF;
    }
    if (D_00206948[0].f4E == 0 && D_00206948[0].fC6 == 0) {
        D_00206948[0].current = id;
        return;
    }
    D_00206948[0].pending = id;
    D_00206948[0].pending_param = param;
}
