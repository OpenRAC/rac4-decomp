/* PAL SCES_532.85 near miss.
 * SIZE 448/444. Keeping the scale live across the two effects adds an extra floating-point save.
 * Reproduce: python3 tools/check_func.py --version pal func_L02_00401080 nonmatching/pal/l02_catacrom_graveyard/func_L02_00401080.c --diff
 */
#include "common.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad[0x3C];
    u8 *owner;
} Slot64;

extern Slot64 D_0023F040[];
extern u128 D_002226D0;
extern u8 *func_004756A8(u8 *moby, s32 range, s32 arg2);
extern u128 func_L01_005A32E0(u8 *moby, u128 pos, f32 x, f32 y, f32 z);
extern void func_L02_00554A30(u8 *moby, u128 pos, u128 vec, s32 a3, s32 t0, s32 t1, u128 vec2,
                              s32 count, f32 a, f32 b, f32 c, f32 d, f32 e);
extern void func_L00_005F32B0(u8 *moby);
extern void func_004E2EF0(s32, s32, u8 *);
extern void func_0046C6B0(u8 *);

/* If this moby owns slot byte +0x2C, spray two scaled samples and finish the effect. */
void func_L02_00401080(u8 *moby) {
    u8 idx;
    u8 *hit;
    f32 scale;
    u128 pos[1];
    u128 got;

    idx = *(u8 *)(moby + 0x2C);
    if (idx == 0xFF || D_0023F040[idx].owner != moby) {
        hit = 0;
    } else {
        hit = func_004756A8(moby, 0x0FFFFFFF, 0);
    }
    if (hit == 0) {
        return;
    }
    scale = *(f32 *)(moby + 0x70);
    got = func_L01_005A32E0(moby, pos[0], scale * 6.0f, 0.0f, scale * -23.0f);
    pos[0] = got;
    func_L02_00554A30(moby, got, D_002226D0, 0, 0, 0, D_002226D0, 8, 3.0f, scale * 1.5f, 1.0f,
                      1.0f, 2.0f);
    got = func_L01_005A32E0(moby, pos[0], -(scale) * 6.0f, 0.0f, scale * -23.0f);
    pos[0] = got;
    func_L02_00554A30(moby, got, D_002226D0, 0, 0, 0, D_002226D0, 8, 3.0f, scale * 1.5f, 1.0f,
                      1.0f, 2.0f);
    func_L00_005F32B0(moby);
    func_004E2EF0(0, 0, moby);
    func_0046C6B0(moby);
}
