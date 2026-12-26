/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct Moby Moby;
struct Moby {
    u8 pad00[0x10];
    vu0_q pos;
    u8 pad20[0xAC - 0x20];
    u8 *vars;
    u8 padB0[0xC0 - 0xB0];
    vu0_q mtx[3];
};

extern s32 multiplayer_match_mode;
extern s32 coop_campaign_active;
f32 rising_sparks_glow_start_size = 1.0f;
extern f32 rising_sparks_glow_end_size;
s32 rising_sparks_glow_alpha = 0x60;
f32 rising_sparks_glow_refraction_spread = 0.01f;
extern void draw_set_default_test(void);
extern f32 lerp_float(f32, f32, f32);
extern void func_L01_0055CC10(vu0_q *, f32, s32, f32, f32, s32);

/* Draws four billboards at heights along the moby's third axis, each with the weight its lane has now. */
void func_L01_004B11C8(Moby *moby) {
    u8 *vars;
    f32 *lane;
    s32 i;
    vu0_q v;

    if (multiplayer_match_mode == 0 && coop_campaign_active == 1)
        return;
    vars = moby->vars;
    draw_set_default_test();
    lane = (f32 *)(vars + 0x30);
    for (i = 0; i < 4; i++) {
        f32 weight;
        s32 count;

        v = vu0_join(vu0_pair_const(0, 0), vu0_z_and_zero(lane[0] * lane[-4]));
        v = vu0_turn(v, moby->mtx);
        v = vu0_add_xyz(v, moby->pos);
        weight = lerp_float(rising_sparks_glow_start_size, rising_sparks_glow_end_size, *lane);
        if (*lane < 0.1f)
            count = (s32)((f32)rising_sparks_glow_alpha * *lane * 10.0f);
        else
            count = (s32)((f32)rising_sparks_glow_alpha * (1.0f - *lane));
        func_L01_0055CC10(&v, weight, count, rising_sparks_glow_refraction_spread, 0.08f, 0);
        lane++;
    }
}
