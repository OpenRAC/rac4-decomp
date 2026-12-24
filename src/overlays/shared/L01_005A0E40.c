/* cflags: -mvu0-use-vf0-vf5 -ffast-math @divpad */
#include "common.h"
#include "vu0.h"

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

extern Camera D_00230080;
f32 D_0021EC88 = 90.0f;

extern void func_0046C1D8(Moby *, s32 *, s32 *);
extern void func_0046C448(Moby *, vu0_q *, vu0_q *, s32);
extern f32 func_004725D8(f32, f32);
extern f32 func_00472630(f32, f32);
extern f32 func_00453B10(f32, f32);
extern Moby *func_0043DAF0(void *, s32, s32, s32, vu0_q, void *, vu0_q, s32, f32, f32, s32, s32, s32, s32);
extern void func_L01_003D2688(void);

static __inline__ f32 larger(f32 a, f32 b) {
    return a < b ? b : a;
}

static __inline__ Moby *throw_part(Moby *moby, s32 part, const vu0_q *place, vu0_q velocity, f32 life) {
    Vec rotation = moby->rotation;

    return func_0043DAF0(moby, 1, moby->kind, part, *place, &rotation, velocity, 0xFF, life, 15.0f, 60, 0, 0x80, 0);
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
s32 func_L01_005A0E40(Moby *moby, BreakState *state, Health *health) {
    s32 mask, unused;
    s32 result = 0;
    vu0_q velocity;

    if (moby->cls == 0) {
        return 0;
    }
    if (state->previous == 0.0f && health->value != 0.0f) {
        s32 i;
        u8 level;

        func_0046C1D8(moby, &mask, &unused);
        level = (s32)(larger(health->value, 0.0f) / health->maximum * 255.0f);
        for (i = 0; i < 15; i++) {
            s32 bit = 1 << i;

            if ((bit & mask) && state->thresholds[i] && state->thresholds[i] < level) {
                moby->parts |= bit;
            }
        }
    }
    if (health->value < state->previous) {
        s32 i, bit;
        u8 level = (s32)(larger(health->value, 0.0f) / health->maximum * 255.0f);

        for (bit = 1, i = 0; i < 15; i++, bit <<= 1) {
            if ((moby->parts & state->mask & bit) && level < state->thresholds[i]) {
                Moby *piece;

                if (moby->kind == 0x2639) {
                    vu0_q place;
                    vu0_q away;

                    func_0046C448(moby, &place, 0, i);
                    {
                        f32 speed = func_004725D8(5.0f, 8.0f) * 0.016666668f;

                        away = vu0_resize_copy(vu0_sub_xyz(place, moby->position), speed);
                    }
                    away = vu0_add_z_lit(away, 0.1f);
                    piece = throw_part(moby, i, &place, away, 500.0f);
                } else {
                    f32 angle = func_00453B10(func_00472630(90.0f, 120.0f) * 0.017453292f, D_00230080.yaw);
                    f32 speed = func_004725D8(2.0f, 4.0f) * 0.016666668f;
                    f32 lift;

                    velocity = flat_direction(velocity, angle, speed);
                    lift = func_004725D8(5.0f, 8.0f) * 0.016666668f;
                    velocity = vu0_set_z(velocity, vu0_float_x(lift));
                    piece = throw_part(moby, i, &moby->position, velocity, D_0021EC88);
                }
                if (piece != 0) {
                    piece->update = func_L01_003D2688;
                }
                moby->parts &= ~bit;
                result = 1;
            }
        }
    }
    state->previous = health->value;
    return result;
}
