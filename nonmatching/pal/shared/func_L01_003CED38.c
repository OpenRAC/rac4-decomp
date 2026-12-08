/* Not matched: PAL SCES_532.85.
 * Exact, but only with func_00472DF8 declared with three arguments.
 * func_00472DF8 is the PAL address of US func_00472518, which src/game/00472518.c defines with
 * two (s32, s32); retail passes a third (a 16-byte stack output), so the extern disagrees with it.
 * Reproduce: python3 tools/check_func.py --version pal func_L01_003CED38 nonmatching/pal/shared/func_L01_003CED38.c --diff
 */
#include "common.h"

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

extern s32 func_00472DF8(void *, s32, void *);
extern u8 D_00230380[];
extern u8 *D_00222D18;
Type2 *D_00220C20__pal = 0;

/* Tests slot index against the shapes of the two regions linked to the current object; sets or clears its flag. */
void func_L01_003CED38(s32 index)
{
    Type1 *link;
    u8 *entry;
    Type3 *region;
    s32 i;
    Quadword out;

    if (D_00220C20__pal == 0)
        return;
    link = D_00220C20__pal->unkAC;
    entry = D_00230380 + index * 0x470;
    if (link->unk5C != -1) {
        region = (Type3 *)(D_00222D18 + (link->unk5C * 0x30 + 0x20));
        for (i = 0; i < region->unk12; i++) {
            if (func_00472DF8(entry, region->unk20[i], &out)) {
                link->unk4E = 1;
                link->unk64 = 1.0f;
                return;
            }
        }
    }
    if (link->unk58 != -1) {
        region = (Type3 *)(D_00222D18 + (link->unk58 * 0x30 + 0x20));
        for (i = 0; i < region->unk12; i++) {
            if (func_00472DF8(entry, region->unk20[i], &out)) {
                link->unk4E = 0;
                link->unk64 = 0.0f;
                return;
            }
        }
    }
}
