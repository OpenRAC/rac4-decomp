/* cflags: -mvu0-use-vf0-vf4 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    vu0_q target;
    s32 rgb;
    s32 half;
} Glow;

typedef struct {
    u8 pad0[4];
    s32 color;
    u8 pad8[2];
    s16 life;
    u8 padC[4];
    vu0_q pos;
    Glow glow;
} Part;

extern s32 timer_tick_short(s16 *);
extern void particle_free(Part *);
extern u32 particle_color_mix(u32, u32, f32);
extern vu0_q camera_position_l00;
extern s32 abs(s32);

/* The length of v. */
static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc), saved));
}

/* Fades a glow particle in and out while it follows the camera. */
void particle_update_camera_glow(Part *particle) {
    Glow *glow = &particle->glow;
    vu0_q diff, offset;
    s32 half;

    if (timer_tick_short(&particle->life)) {
        particle_free(particle);
        return;
    }
    diff = vu0_sub_xyz(camera_position_l00, glow->target);
    if (length(diff) > 5.0f) {
        offset = vu0_resize_at(&diff, 1.25f);
    } else {
        offset = vu0_scale_xyz(diff, vu0_scalar(0x3E800000));
    }
    particle->pos = vu0_add_xyz(glow->target, offset);
    half = glow->half;
    {
        f32 level = half - abs(particle->life - half);

        particle->color = particle_color_mix(0, glow->rgb, level / half);
    }
}
