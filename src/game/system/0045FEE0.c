#include "common.h"
#include "names/resident_data.h"

extern s32 current_level;
extern u8 D_000C2900[];
enum { limit = 0xC2500 };
extern s32 func_0011EF60(s32);
s32 D_0021EF14 = 0;

/* On levels 1 to 39, allocates a block of 0xC2500 bytes and keeps its pointer, provided the
   address D_000C2900 is at least that large. */
void func_0045FEE0(void) {
    s32 skip = 0;
    s32 test;
    if (current_level == 0 || current_level >= 40) {
        skip = 1;
    }
    if (skip != 0) {
        test = 1;
    } else {
        test = 0;
    }
    if (test == 0 && limit - 1 < (s32)D_000C2900) {
        D_0021EF14 = func_0011EF60(limit);
    }
}


extern void func_0011EFB0(s32 arg0);

/* Frees the block kept in D_0021EF14, if any, and clears it. */
void func_0045FF50(void) {
    if (D_0021EF14 != 0) {
        func_0011EFB0(D_0021EF14);
        D_0021EF14 = 0;
    }
}

