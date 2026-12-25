/* cflags: @stackargs -mvu0-use-vf0-vf2 */
#include "common.h"
#include "stack_args.h"
#include "vu0.h"
#include "names/pal/game.h"

typedef void (*Fn)(s32, s32 *, s32, s32, s32, f32, f32);

extern s32 D_0021EEA8;
extern void func_0046CAB8(u8 *, s32 *, s32 *);
extern f32 func_00472F70(void);
extern f32 func_00472EB8(f32, f32);
extern s32 func_00472E70(s32, s32);
extern s32 moby_spawn_debris(void *, s32, s32, s32, vu0_q, void *, vu0_q, s32, f32, f32, s32, s32, s32, s32);
extern Fn *class_vtable_get_kind0(s32, s32);

/* The sum of two velocities. */
static __inline__ vu0_q add_velocity(vu0_q velocity, const vu0_q *base) {
    return vu0_add_xyz(velocity, *base);
}

/* A life of more than 180 frames is cut to a random one that is not shorter than that. */
static __inline__ s32 limit_life(s32 life) {
    return life > 180 ? func_00472E70(180, life) : life;
}

void func_0047BC58(u8 *moby, s32 mask, vu0_q base, f32 speed_min, f32 speed_max, f32 rise_min, f32 rise_max, u8 type, f32 spin, f32 size, s32 life, s32 color, s32 is_reported, s32 reason, f32 strength, f32 unused_scale, s32 unused_h, s32 unused_h2, u8 *parent, s32 flags) STACK_ARGS;

/* Throws up to 15 pieces off a broken moby, one for each set bit of the mask, then hands them to a class callback.
 * velocity is read before it is set, as on the disc: only its w is left. */
void func_0047BC58(u8 *moby, s32 mask, vu0_q base, f32 speed_min, f32 speed_max, f32 rise_min, f32 rise_max, u8 type, f32 spin, f32 size, s32 life, s32 color, s32 is_reported, s32 reason, f32 strength, f32 unused_scale, s32 unused_h, s32 unused_h2, u8 *parent, s32 flags) {
    s32 pieces[15];
    union { vu0_q q; f32 f[4]; } spot;
    s32 first_bangle, last_bangle;
    s32 piece, vf15;
    vu0_q velocity;
    s32 count = 0;
    s32 i = 0;
    f32 heading, scale, piece_size, piece_spin;
    Fn *callback;

    if (!parent) {
        parent = moby;
    }
    for (i = 0; i < 15; i++) {
        if (((mask >> i) ^ 1) & 1) {
            continue;
        }
        func_0046CAB8(moby, &first_bangle, &last_bangle);
        heading = func_00472F70();
        scale = func_00472EB8(speed_min, speed_max) * 0.020000001f;
        vu0_sin_cos(heading, spot.f, vf15);
        velocity = vu0_set_xyz(velocity, vu0_join(vu0_quad_floats(spot.f[1] * scale, spot.f[0] * scale), vu0_pair_const(0, 0)));
        velocity = vu0_set_z(velocity, vu0_float_x(func_00472EB8(rise_min, rise_max) * 0.020000001f));
        if (D_0021EEA8) {
            velocity = vu0_turn_self(velocity, (vu0_q *)(moby + 0xC0));
        }
        velocity = add_velocity(velocity, &base);
        if (size == -1.0f) {
            piece_size = func_00472EB8(200.0f, 350.0f);
        } else {
            piece_size = func_00472EB8(size * 0.75f, size * 1.25f);
        }
        if (spin == -1.0f) {
            piece_spin = func_00472EB8(10.0f, 20.0f);
        } else {
            piece_spin = func_00472EB8(spin * 0.75f, spin * 1.25f);
        }
        life = limit_life(life);
        piece = moby_spawn_debris(parent, 2, *(s16 *)(moby + 0xBC), i, *(vu0_q *)(moby + 0x10), (spot.q = *(vu0_q *)(moby + 0xF0), &spot), velocity, type, piece_size, piece_spin, life, color, 0x80, flags);
        pieces[count] = piece;
        if (piece) {
            count++;
        }
    }
    if (is_reported) {
        callback = class_vtable_get_kind0(0x1CD7, 4);
        if (callback) {
            (*callback)(count, pieces, reason, 7, 5, strength, -100000.0f);
        }
    }
}
