#include "common.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x54];
    s32 f54;
} Type1;

typedef struct {
    u8 pad[0xAC];
    Type1 *fAC;
} Type2;

typedef struct {
    u8 pad0[0x12];
    s16 f12;
    u8 pad14[0xC];
    s32 *f20;
    u8 pad24[0xC];
} Type3;

typedef struct {
    u8 pad0[0x20];
    Type3 f20[1];
} Type4;

/* Keep the retail gp-relative load. The strong definition is in src/pal/overlays/shared/effects/L01_003CEE88.c. */
Type2 *D_L01_00220C20 __attribute__((weak)) = 0;
extern s32 D_00390250[];
extern Type4 *D_00222D18;
typedef struct {
    u8 pad0[0x3C];
    f32 f3C;
    u8 pad40[0x40];
} Type5;

extern u8 *level_cuboids;

extern void ribbon_strip_build_cylinder(s32 idx, u128 a, u128 b, u128 c, s32 d, s32 e, s32 f, s32 g, s32 *out, s32 h);
extern void ribbon_strip_build_flat(s32 idx, u128 a, u128 b, u128 c, s32 d, s32 e, s32 f, s32 g, s32 *out, s32 h);

/* Does nothing when D_L01_00220C20 is null; takes entry D_00390250[idx] of the D_00222D18 list picked by D_L01_00220C20->fAC->f54 and, when it is below the list count, calls `ribbon_strip_build_cylinder` if its `level_cuboids` record has f3C == 0.0f, else `ribbon_strip_build_flat`, with all arguments; otherwise stores 0 to *out. */
void func_L01_003CE290(s32 idx, u128 a, u128 b, u128 c, s32 d, s32 e, s32 f, s32 g, s32 *out_count, s32 h)
{
    Type3 *list;
    s32 n;

    if (D_L01_00220C20 == 0) {
        return;
    }
    list = &D_00222D18->f20[D_L01_00220C20->fAC->f54];
    n = D_00390250[idx];
    if (n < list->f12) {
        if (((Type5 *)(level_cuboids + (list->f20[n] << 7)))->f3C == 0.0f) {
            ribbon_strip_build_cylinder(idx, a, b, c, d, e, f, g, out_count, h);
        } else {
            ribbon_strip_build_flat(idx, a, b, c, d, e, f, g, out_count, h);
        }
    } else {
        *out_count = 0;
    }
}
