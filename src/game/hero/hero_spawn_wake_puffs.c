/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0xA0];
    vu0_q position;
    u8 padB0[8];
    f32 yaw;
    u8 padBC[0x2E0 - 0xBC];
    f32 height;
    u8 pad2E4[0x1E48 - 0x2E4];
    s16 ticks;
    u8 pad1E4A[0x25C4 - 0x1E4A];
    f32 rate;
} Hero;

typedef struct {
    f32 seconds;
} FrameTime;

extern FrameTime seconds_per_frame;
extern f32 angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern void particle_spawn_spinning_puff(vu0_q *, vu0_q *, f32 *, f32, f32);

/* Once the tick counter passes threshold, throws two wake puffs behind the hero, angled to either
   side, and restarts the counter (at random below period, if not 0). */
void hero_spawn_wake_puffs(Hero *hero, s32 period, s32 threshold) {
    f32 pair[2];
    vu0_q out[2];
    f32 angle;
    s32 i;

    if (threshold < ++hero->ticks) {
        for (i = 0; i < 2; i++) {
            u64 zw;
            f32 scale;
            f32 k;
            f32 back;
            s32 vf15;
            vu0_q step;

            if (i == 0) {
                angle = angle_add(hero->yaw, 0.785398f);
            } else {
                angle = angle_sub(hero->yaw, 0.785398f);
            }
            scale = seconds_per_frame.seconds;
            k = scale * 0.6f * hero->rate;
            back = scale * 1.5f * hero->rate;
            vu0_sin_cos(angle, pair, vf15);
            zw = vu0_zw_const(0);
            out[0] = vu0_join(vu0_quad_xy(pair[1] * k, pair[0] * k), zw);
            step = vu0_scale_lit(out[0], 18.0f);
            out[1] = vu0_add_xyz(hero->position, step);
            vu0_sin_cos(hero->yaw, pair, vf15);
            out[1] = vu0_set_z(out[1], vu0_load_x(hero->height));
            out[0] = vu0_sub_xyz(out[0], vu0_join(vu0_quad_xy(pair[1] * back, pair[0] * back), zw));
            particle_spawn_spinning_puff(&out[1], &out[0], &hero->height, rand_range(0.4f, 0.5f), i == 0 ? 2.0f : -2.0f);
            if (period != 0) {
                hero->ticks = rand_below(period);
            } else {
                hero->ticks = 0;
            }
        }
    }
}
