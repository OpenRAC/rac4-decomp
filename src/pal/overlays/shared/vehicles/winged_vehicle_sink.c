/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x250];
    vu0_q velocity;
    u8 pad260[0x68];
    s32 timer;
    u8 pad2CC[0x24];
    s32 speed;
} Vehicle;

typedef struct {
    u8 pad0[0x170];
    Vehicle *state;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xA0];
    vu0_q axes[3];
    f32 angle[3];
} Moby;

extern f32 rand_range_pal(f32, f32);
extern s32 rand_int_pal(s32, s32);
extern void sound_play_moby_pal(s32, s32, Moby *);
extern void timer_tick_pal(s32 *);
extern void winged_vehicle_spawn_splashes(Moby *, vu0_q *, s32, s32, s32);

/* The three axes of a moby from its angles. */
static __inline__ void set_axes(Moby *moby, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;
    vu0_q x, y, z;

    vu0_sin_cos(angle[0], sc, vf15);
    sx = sc[0];
    cx = sc[1];
    vu0_sin_cos(angle[1], sc, vf15);
    sy = sc[0];
    cy = sc[1];
    vu0_sin_cos(angle[2], sc, vf15);
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    x = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    y = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    z = vu0_join(vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz), vu0_z_and_zero(cx * cy));
    moby->axes[1] = y;
    moby->axes[2] = z;
    moby->axes[0] = x;
}

/* Changes the length of a vector. */
static __inline__ void scale(vu0_q *v, f32 length) {
    *v = vu0_scale_xyz(*v, vu0_float_x(length));
}

/* Lets a sinking vehicle splash every fifth frame, tilts it, lowers it and sets its axes. */
void winged_vehicle_sink(Moby *moby, Vars *vars) {
    vu0_q offset;
    Vehicle *state = vars->state;

    if (state->timer == 150) {
        sound_play_moby_pal(10, 0, moby);
    }
    if (state->timer > 100 && state->timer % 5 == 0) {
        const vu0_q *axes = moby->axes;
        vu0_q x = axes[0], y, z;

        scale(&x, rand_range_pal(-1.0f, 1.0f));
        y = axes[1];
        scale(&y, rand_range_pal(-0.5f, 0.5f));
        x = vu0_add_xyz(x, y);
        z = axes[2];
        scale(&z, rand_range_pal(-0.5f, 0.0f));
        offset = vu0_add_xyz(x, z);
        winged_vehicle_spawn_splashes(moby, &offset, 2, rand_int_pal(5, 10), 2);
    }
    moby->angle[0] += 0.002792527f;
    moby->angle[1] += 0.0020943952f;
    set_axes(moby, moby->angle);
    moby->position = vu0_sub_z(moby->position, vu0_const_x(0x3BC49BA7));
    state->speed = 0;
    state->velocity = vu0_zero_r();
    timer_tick_pal(&state->timer);
}
