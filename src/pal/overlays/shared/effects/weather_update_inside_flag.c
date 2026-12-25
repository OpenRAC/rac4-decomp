#include "common.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef unsigned int Quadword __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x4E];
    u8 unk4E;
    u8 pad4F[0x58 - 0x4F];
    s32 unk58;
    s32 unk5C;
    u8 pad60[0x64 - 0x60];
    f32 unk64;
} Type1;

typedef struct {
    u8 pad0[0xAC];
    Type1 *unkAC;
} Type2;

typedef struct {
    u8 pad0[0x12];
    s16 unk12;
    u8 pad14[0x20 - 0x14];
    s32 *unk20;
} Type3;

extern s32 func_00472518(s32, s32, void *);
extern u8 cameras[];
extern u8 *D_00222D18;
/* Strong definition in L01_003CEE88.c, as in L01_003CE290.c. */
Type2 *D_L01_00220C20 __attribute__((weak)) = 0;

/* Tests slot index against the shapes of the two regions linked to the current object; sets or clears its flag. */
void weather_update_inside_flag(s32 index)
{
    Type1 *link;
    u8 *entry;
    Type3 *region;
    s32 i;
    Quadword out;

    if (D_L01_00220C20 == 0)
        return;
    link = D_L01_00220C20->unkAC;
    entry = cameras + index * 0x470;
    if (link->unk5C != -1) {
        region = (Type3 *)(D_00222D18 + (link->unk5C * 0x30 + 0x20));
        for (i = 0; i < region->unk12; i++) {
            if (func_00472518((s32)entry, region->unk20[i], &out)) {
                link->unk4E = 1;
                link->unk64 = 1.0f;
                return;
            }
        }
    }
    if (link->unk58 != -1) {
        region = (Type3 *)(D_00222D18 + (link->unk58 * 0x30 + 0x20));
        for (i = 0; i < region->unk12; i++) {
            if (func_00472518((s32)entry, region->unk20[i], &out)) {
                link->unk4E = 0;
                link->unk64 = 0.0f;
                return;
            }
        }
    }
}
