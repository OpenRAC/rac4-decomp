/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    s16 f0;
    s16 bursts_enabled;
    s32 puff_timer;
} ChimneySmokeVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    ChimneySmokeVars *vars;
} SmokeMoby;

extern s32 timer_tick_pal(s32 *);
extern s32 rand_int_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern s32 camera_test_sphere(vu0_q, f32, f32 *);
extern u8 *particle_spawn_size_color_blend(vu0_q *, vu0_q *, s32, s32, u32, u32, f32, f32, f32, s32);

/*
 * Smoke of a chimney that is in view: now and then a burst of ten fast puffs, and a slow puff every ten frames.
 * ways[0] is unused, as on the disc: its frame has 16 bytes at sp+0 that no instruction reads or writes, below the
 * spark's velocity (ways[1], sp+0x10) and the puff's (ways[2], sp+0x20).
 */
void chimney_smoke_update_l08(SmokeMoby *self) {
    ChimneySmokeVars *vars;
    vu0_q ways[3];
    u8 *puff;
    s32 kind;
    s32 i;

    if (camera_test_sphere(vu0_set_w(self->position, vu0_w_const(0x3F00)), 100000.0f, NULL) == -1) {
        return;
    }
    vars = self->vars;
    ways[2] = vu0_pack(vu0_pair_const(0, 0), vu0_pair_const(0x3D4CCCCD, 0));
    if (timer_tick_pal(&vars->puff_timer) == 0) {
        return;
    }
    kind = 6;
    if (vars->bursts_enabled != 0 && rand_int_pal(0, 10) == 0) {
        kind = 5;
    }
    if (rand_int_pal(0, 40) == 0) {
        u8 *spark;

        for (i = 0; i < 10; i++) {
            vu0_q factor = vu0_float_x(rand_int_pal(1, 5));

            ways[1] = vu0_scale_xyz(ways[2], factor);
            spark = particle_spawn_size_color_blend(&self->position, &ways[1], (rand_range_pal(40.0f, 100.0f) * 5.0f + 2.0f) / 6.0f, 3, 0x60204080, 0x00204080, 1000000.0f,
                                 1000000.0f, -10.0f, 7);
            if (spark != NULL) {
                spark[3] = 0x48;
                spark[9] = 0xF2;
            }
        }
    }
    puff = particle_spawn_size_color_blend(&self->position, &ways[2], (rand_range_pal(80.0f, 200.0f) * 5.0f + 2.0f) / 6.0f, 3, 0x50102020, 0x00303030, 500000.0f, 3000000.0f,
                         -10.0f, kind);
    if (puff != NULL) {
        puff[3] = 0x44;
        puff[9] = 0xF2;
        vars->puff_timer = 10;
    }
}
