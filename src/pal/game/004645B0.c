#include "common.h"

typedef struct {
    s32 offs[0x53];
} Row_4645B0;

typedef struct {
    u8 pad[0xDAB8];
    s32 hdr;
    s32 base;
    u8 pad2[0x38];
    Row_4645B0 rows[1];
} State_4645B0;

extern State_4645B0 D_001C20C0[];
extern s32 D_00237100[];
extern u8 D_001CFB78[];
extern void func_001638E8(s32, s32, s32, s32, void *, s32, s32);

s32 func_004645B0(s32 i) {
    State_4645B0 *s = D_001C20C0;
    s32 n = D_00237100[0x1C];
    s32 arg = D_00237100[0x2A];
    s32 start = s->rows[n].offs[i];
    s32 size = s->rows[n].offs[i + 1] - start;

    if (size > 0) {
        func_001638E8(0, arg, start + s->base, size, D_001CFB78, 0, 0);
    }
    return 1;
}
