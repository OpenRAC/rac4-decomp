#include "common.h"
#include "vu0.h"

extern s32 func_L00_00702148(s32, s32);

typedef struct {
    u8 pad0[3];
    u8 f3;
    u8 f4;
    u8 pad5[0xB];
    f32 f10[3];
    f32 f1C[3];
} Type1;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0x8C];
    u8 *fAC;
} Type2;

/* Unpack two vec3 triples into the type-8 entry and add 10x lookup to +0x4. */
void func_L00_00581AB8(Type2 *moby, Type1 *entry) {
    if (entry->f3 == 8) {
        u8 *p = moby->fAC;
        vec_unpack(entry->f10, moby->f10);
        vec_unpack(entry->f1C, moby->f10);
        entry->f4 += func_L00_00702148(*(s32 *)(*(u8 **)(p + 0x344) + 0x26E4), 0xF) * 10;
    }
}
