/* cflags: -mvu0-use-vf0-vf5 -ffast-math @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[4];
    s32 cls;
    u8 pad28[0x74 - 0x28];
    u16 parts;
    u8 pad76[0xA8 - 0x76];
    void (*update)(void);
    u8 padAC[0xBC - 0xAC];
    s16 kind;
    u8 padBE[0xF0 - 0xBE];
    Vec rotation;
} Moby;

typedef struct {
    u8 thresholds[16];
    f32 previous;
    s16 mask;
} BreakState;

typedef struct {
    f32 value;
    s32 maximum;
} Health;

typedef struct {
    u8 pad0[0x158];
    f32 yaw;
} Camera;

extern Camera view_camera_state;
f32 broken_part_life = 90.0f;

extern void moby_get_bangle_mask(Moby *, s32 *, s32 *);
extern void moby_get_bangle_points(Moby *, vu0_q *, vu0_q *, s32);
extern f32 rand_range_pal(f32, f32);
extern f32 rand_range_signed_pal(f32, f32);
extern f32 angle_add_pal(f32, f32);
extern Moby *moby_spawn_debris(void *, s32, s32, s32, vu0_q, void *, vu0_q, s32, f32, f32, s32, s32, s32, s32);
extern void fading_attachment_update_pal(void);

static __inline__ f32 larger(f32 a, f32 b) {
    return a < b ? b : a;
}

static __inline__ Moby *throw_part(Moby *moby, s32 part, const vu0_q *place, vu0_q velocity, f32 life) {
    Vec rotation = moby->rotation;

    return moby_spawn_debris(moby, 1, moby->kind, part, *place, &rotation, velocity, 0xFF, life, 15.0f, 60, 0, 0x80, 0);
}

static __inline__ vu0_q flat_direction(vu0_q v, f32 angle, f32 speed) {
    f32 pair[2];
    s32 vf15;
    vu0_q lanes = vu0_call_c60(angle, vf15);

    pair[0] = vec_x(lanes);
    pair[1] = vec_x(__builtin_prot3w(lanes));
    return vu0_set_xyz(v, vu0_join(vu0_quad_floats(pair[1] * speed, pair[0] * speed), vu0_pair_const(0, 0)));
}

/* Breaks parts off a moby as its health falls below their levels and throws each one away. On first use it marks the parts
 * that can break. Returns 1 if any broke. velocity is read before it is set, as on the disc: only its w is left. */
s32 moby_break_off_parts(Moby *moby, BreakState *break_state, Health *health) {
    s32 mask, unused;
    s32 result = 0;
    vu0_q velocity;

    if (moby->cls == 0) {
        return 0;
    }
    if (break_state->previous == 0.0f && health->value != 0.0f) {
        s32 i;
        u8 level;

        moby_get_bangle_mask(moby, &mask, &unused);
        level = (s32)(larger(health->value, 0.0f) / health->maximum * 255.0f);
        for (i = 0; i < 15; i++) {
            s32 bit = 1 << i;

            if ((bit & mask) && break_state->thresholds[i] && break_state->thresholds[i] < level) {
                moby->parts |= bit;
            }
        }
    }
    if (health->value < break_state->previous) {
        s32 i, bit;
        u8 level = (s32)(larger(health->value, 0.0f) / health->maximum * 255.0f);

        for (bit = 1, i = 0; i < 15; i++, bit <<= 1) {
            if ((moby->parts & break_state->mask & bit) && level < break_state->thresholds[i]) {
                Moby *piece;

                if (moby->kind == 0x2639) {
                    vu0_q place;
                    vu0_q away;

                    moby_get_bangle_points(moby, &place, 0, i);
                    {
                        f32 speed = rand_range_pal(5.0f, 8.0f) * 0.020000001f;

                        away = vu0_resize_copy(vu0_sub_xyz(place, moby->position), speed);
                    }
                    away = vu0_add_z_lit(away, 0.1f);
                    piece = throw_part(moby, i, &place, away, 500.0f);
                } else {
                    f32 angle = angle_add_pal(rand_range_signed_pal(90.0f, 120.0f) * 0.017453292f, view_camera_state.yaw);
                    f32 speed = rand_range_pal(2.0f, 4.0f) * 0.020000001f;
                    f32 lift;

                    velocity = flat_direction(velocity, angle, speed);
                    lift = rand_range_pal(5.0f, 8.0f) * 0.020000001f;
                    velocity = vu0_set_z(velocity, vu0_float_x(lift));
                    piece = throw_part(moby, i, &moby->position, velocity, broken_part_life);
                }
                if (piece != 0) {
                    piece->update = fading_attachment_update_pal;
                }
                moby->parts &= ~bit;
                result = 1;
            }
        }
    }
    break_state->previous = health->value;
    return result;
}
