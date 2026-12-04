/* PAL SCES_532.85 near miss.
 * SIZE ours 448 / disc 444. The defined seed replaces retail's first raw stack load.
 * The two transforms keep the incoming value confined to W. With this mode the
 * particle constructor replaces W before using the position.
 * Reproduce with python3 tools/check_func.py --version pal func_L02_00401080
 * nonmatching/pal/l02_catacrom_graveyard/func_L02_00401080.c --diff.
 */
#include "pal/effect_0041B550.h"
#include "pal/moby_hit_lookup.h"

extern PalEffectQuad D_L02_002226D0;
extern PalEffectQuad func_L01_005A32E0(u8 *moby, PalEffectQuad pos, f32 x, f32 y, f32 z);
extern void func_L02_00554A30(u8 *moby, PalEffectQuad pos, PalEffectQuad vec, s32 a3, s32 t0, s32 t1, PalEffectQuad vec2,
                              s32 count, f32 a, f32 b, f32 c, f32 d, f32 e);
extern void func_L00_005F32B0(u8 *moby);
extern void func_004E2EF0(s32, s32, u8 *);
extern void func_0046C6B0(u8 *);

/* If this moby owns slot byte +0x2C, spray two scaled samples and finish the effect. */
void func_L02_00401080(u8 *moby) {
    u8 idx;
    u8 *hit;
    f32 scale;
    PalEffectQuad pos;

    idx = *(u8 *)(moby + 0x2C);
    if (idx == 0xFF || D_002424C0[idx].moby != moby) {
        hit = 0;
    } else {
        hit = func_004756A8__pal(moby, 0x0FFFFFFF, 0);
    }
    if (hit == 0) {
        return;
    }
    scale = *(f32 *)(moby + 0x70);
    /* Retail loads an unwritten stack slot for the first transform.
     * The transform replaces XYZ. Its remaining input contributes only to W,
     * which the particle constructor sets to 1.0f before using the position.
     * The second transform reuses the first result and again replaces XYZ.
     */
    pos = func_L01_005A32E0(moby, 0, scale * 6.0f, 0.0f, scale * -23.0f);
    func_L02_00554A30(moby, pos, D_L02_002226D0, 0, 0, 0, D_L02_002226D0, 8, 3.0f, *(f32 *)(moby + 0x70) * 1.5f, 1.0f,
                      1.0f, 2.0f);
    scale = *(f32 *)(moby + 0x70);
    pos = func_L01_005A32E0(moby, pos, -scale * 6.0f, 0.0f, scale * -23.0f);
    func_L02_00554A30(moby, pos, D_L02_002226D0, 0, 0, 0, D_L02_002226D0, 8, 3.0f, *(f32 *)(moby + 0x70) * 1.5f, 1.0f,
                      1.0f, 2.0f);
    func_L00_005F32B0(moby);
    func_004E2EF0(0, 0, moby);
    func_0046C6B0(moby);
}
