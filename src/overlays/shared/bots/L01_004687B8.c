#include "common.h"
#include "names/game.h"

extern u8 D_00399790[];

extern s32 rand_below(s32);
extern void func_L00_00710C48(u8 *);
extern void func_00484098(u8 *);
extern void func_00488870(u8 *, f32, f32, f32, f32);
extern void func_004888E0(u8 *, f32, f32, f32, f32, f32, f32, f32);
extern void func_00488980(u8 *, f32, f32, f32);
extern void func_004844E0(u8 *, void *, s32);
extern void func_L01_005B0B70(u8 *, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_005BAE58(u8 *, void *, s32, f32, f32);
extern void func_L01_00569EA0(u8 *);
extern void func_L01_00468D48(u8 *);
extern void func_L01_00468CC0(u8 *, s32);

typedef struct {
    u8 pad0[0x10];
    f32 x10;
    f32 x14;
} Sub50;

typedef struct {
    u8 pad0[0x1A];
    s16 x1A;
    s16 x1C;
    u8 pad1E[0x26];
    f32 x44;
} Sub310;

typedef struct {
    f32 x0;
    s32 x4;
    u8 x8[4];
    u8 pad0C[8];
    f32 x14;
    u8 pad18[0x14];
    s16 x2C;
    u8 pad2E[2];
    u8 x30;
    u8 pad31;
    u8 x32;
    u8 pad33[3];
    u8 x36;
    u8 pad37[5];
    u8 x3C;
} Sub280;

/* Initializes a bot: fills the blocks in its pvars with its movement, animation and health-like
   parameters, then either sets it up fully when the bytes at vars+0x458 and +0x459 are both set
   or calls the simpler setup. */
void func_L01_004687B8(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    Sub50 *follow;
    Sub310 *s310;
    Sub280 *stats;
    u8 *block_3f0;
    s32 i;

    if (rand_below(2)) {
        *(u16 *)(moby + 0x34) |= 0x8000;
    }
    func_L00_00710C48(moby);
    func_00484098(moby);
    func_00488870(moby, 1.0f, 1.0f, 2.0f, 6.0f);
    func_004888E0(moby, 0.0055555557f, 0.0055555557f, 0.16666667f, 0.16666667f, 0.06666667f, 0.06666667f, 0.18333334f);
    func_00488980(moby, 0.012120343f, 0.012120343f, 0.41887906f);
    follow = (Sub50 *)(vars + 0x50);
    follow->x10 = 0.5f;
    follow->x14 = 0.5f;
    *(s32 *)(vars + 0x50) |= 0x102;
    func_004844E0(moby, D_00399790, 0);
    func_L01_005B0B70(moby, 0x1A, 7, 1, -1, 0xFFFF, 0xFFFF, -1, -1);
    s310 = (Sub310 *)(vars + 0x310);
    s310->x1C = 3;
    s310->x1A = 5;
    s310->x44 = 2.25f;
    stats = (Sub280 *)(vars + 0x280);
    stats->x2C = 8;
    stats->x30 = 20;
    stats->x32 = 14;
    stats->x14 = 1.5f;
    stats->x3C = 1;
    stats->x36 = 0;
    if (stats->x4 < 2) {
        stats->x4 = 20;
        *(f32 *)(vars + 0x280) = (f32)*(s32 *)(vars + 0x284);
    }
    for (i = 0; i < 4; i++) {
        if (stats->x8[i] < 2) {
            stats->x8[i] = 1;
        }
    }
    func_L01_005BAE58(moby, moby + 0x10, 0x8300, 1.0f, 4.0f);
    block_3f0 = vars + 0x3F0;
    *(f32 *)(block_3f0 + 4) = 1.0f;
    *(s32 *)(block_3f0 + 8) |= 4;
    *(u16 *)(moby + 0x36) |= 0x10;
    func_L01_00569EA0(vars + 0x438);
    if (vars[0x458] != 0 && vars[0x459] != 0) {
        func_L01_00468D48(moby);
    } else {
        func_L01_00468CC0(moby, 1);
    }
}
