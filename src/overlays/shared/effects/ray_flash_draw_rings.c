/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 colors;
    u8 pad1[5];
    s16 time;
    u8 pad8[2];
    u8 kind;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[0x50];
    f32 scale;
    u8 pad74[0x38];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q basis[3];
} Moby;

extern vu0_q camera_position;
extern s32 vehicle_color_get(u64);
extern void ray_flash_draw_ring(const vu0_q *axes, vu0_q place, s32 kind, s32 count, s32 period, u32 alpha, s32 mode, u32 color, f32 offset, f32 size, f32 inner, f32 outer);

/* The dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}

/* The point at a distance along the first axis. */
static __inline__ vu0_q along(Moby *moby, vu0_q distance) {
    return vu0_add_xyz(moby->pos, vu0_scale_xyz(vu0_scale_xyz(moby->basis[0], distance), vu0_load_x(moby->scale)));
}

/* Sets a vector to another one scaled to length 1; a zero vector stays zero. */
static __inline__ void unit_at(vu0_q *to, vu0_q v) {
    *to = v;
    vu0_normalize(to);
}

/* Draws the three rings of a muzzle blast, the nearest to the camera last. */
void ray_flash_draw_rings(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q way, place;
    f32 part, side;
    u8 alpha;

    if (vars->kind == 1) {
        place = along(moby, vu0_lit_x(0.4f));
    } else {
        place = along(moby, vu0_lit_x(-0.7f));
    }
    part = (f32)vars->time / 19.0f;
    alpha = part * 255.0f;
    unit_at(&way, vu0_sub_xyz(camera_position, moby->pos));
    side = dot(moby->basis[0], way);
    {
        s32 order[3];
        s32 i, frame;
        u32 color;
        f32 tilt;
        if (side < -0.8f) {
            order[0] = 2;
            order[1] = 1;
            order[2] = 0;
        } else {
            order[0] = 0;
            order[1] = 1;
            order[2] = 2;
        }
        frame = 20 - vars->time;
        if (frame >= 8) {
            frame = 7;
        }
        if (frame <= 0) {
            frame = 1;
        }
        if (vars->kind == 1) {
            color = (vehicle_color_get(vars->colors >> 4) & 0xFFFFFF) | 0x7F000000;
        } else {
            color = 0x7F407FFF;
        }
        tilt = 1.0f - fabs_asm(side);
        for (i = 0; i < 3; i++) {
            f32 inner = tilt * 0.3f;
            f32 outer = 4.5f;

            switch (order[i]) {
                case 0:
                    ray_flash_draw_ring(moby->basis, place, frame, 62, 10, alpha, 2, color, moby->scale * 18.0f, moby->scale * 1.8f, inner, outer);
                    break;
                case 1:
                    ray_flash_draw_ring(moby->basis, place, frame, 31, 10, alpha, 0, color, (15.4f - part * 15.4f * 0.35f) * moby->scale, ((part + part) * 1.4f + 2.0f) * moby->scale, inner, outer);
                    break;
                case 2:
                    inner = 0.5f - tilt * 0.2f;
                    outer = tilt + tilt + outer;
                    ray_flash_draw_ring(moby->basis, place, frame, 21, 10, alpha, 0, color, (12.82f - part * 12.82f * 0.7f) * moby->scale, ((part + part) * 3.0f + 2.0f) * moby->scale, inner, outer);
                    break;
            }
        }
    }
}
