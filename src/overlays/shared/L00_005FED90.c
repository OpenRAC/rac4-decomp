#include "common.h"

typedef struct Type1 {
    char p0[0x3C];
    s16 f3C;
    s16 f3E;
    char p40[0x48 - 0x40];
    s16 f48;
    char p4A[0x4E - 0x4A];
    s16 f4E;
    char p50[0xC6 - 0x50];
    s16 fC6;
} Type1;

extern Type1 D_00206948[];
extern s32 func_L00_005E60D0(s32, s32);
extern void func_L00_005FEDE8(s32, s32, s32);
extern void func_L00_005FF120(s32 arg0, s32 arg1);

s32 D_0021EC08 = 0;
s32 D_0021EC0C = 0;

// Store a range start and length, then play the looked-up entry through one of two paths.
void func_L00_005FED90(s32 arg0, s32 arg1) {
    s32 id;

    D_0021EC08 = arg0;
    D_0021EC0C = arg1 - arg0 + 1;
    id = func_L00_005E60D0(arg0, arg1) * 2;
    if (D_00206948[0].f4E != 0) {
        func_L00_005FF120(id, -1);
    } else {
        func_L00_005FEDE8(id, 1, 0x400);
    }
}
