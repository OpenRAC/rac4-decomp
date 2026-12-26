/* cflags: @divpad -mvu0-use-vf0-vf9 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    s32 a[4];
} Colors;

typedef struct {
    vu0_q velocity;
    f32 spin_x;
    f32 spin_y;
    s16 frames_left;
    s16 lifetime;
    f32 base_scale;
    s32 thin_smoke;
    s32 collides;
    u16 smoke_count;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x31 - 0x20];
    u8 x31;
    u8 pad32[0x67 - 0x32];
    u8 x67;
    u8 pad68[0x70 - 0x68];
    f32 scale;
    u8 pad74[0xAC - 0x74];
    Vars *vars;
    u8 padB0[0xF0 - 0xB0];
    f32 xF0;
    f32 pitch;
} Moby;

extern Colors D_L01_00220D60;
extern vu0_q coll_normal;
extern s32 rand_below_pal(s32);
extern f32 rand_range_pal(f32, f32);
extern s32 color_swap_channels_pal(s32, s32);
extern s32 particle_spawn_smoke_puff(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, s32);
extern f32 angle_add_pal(f32, f32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, Moby *, s32);
extern vu0_q vector_reflect_off_plane(vu0_q, vu0_q);
extern vu0_q moby_gravity_move_point(Moby *, vu0_q, f32);
extern s32 vector_any_component_below(vu0_q, f32);
extern void moby_delete_pal(Moby *);
extern s32 timer_tick_short(s16 *);

static __inline__ void vec_add(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    *out = vu0_add_xyz(*a, *b);
}

static __inline__ vu0_q add_to(vu0_q b, vu0_q a) {
    return vu0_add_xyz(a, b);
}

static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];
    return vu0_read_x(vu0_sqrt(vu0_sum_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

/* Updates a flying debris piece: it may leave smoke, tumbles, moves (bouncing off the world when set
   to), falls, shrinks over the last quarter of its life and is removed when it expires or leaves
   the world. */
void debris_update(Moby *moby) {
    Vars *pvars = moby->vars;
    s32 may_smoke = 1;
    s32 fade_frames;

    if (pvars->thin_smoke != 0) {
        if (rand_below_pal(2)) {
            may_smoke = 0;
        }
    }
    if ((moby->x67 & 1) && may_smoke) {
        Colors colors = D_L01_00220D60;
        vu0_q direction;
        f32 x = rand_range_pal(-1.0f, 1.0f);
        f32 y = rand_range_pal(-1.0f, 1.0f);
        f32 z = rand_range_pal(-1.0f, 1.0f);

        direction = vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
        direction = vu0_resize_copy(direction, 0.020000001f);
        if (moby->x67 & 0xFE) {
            s32 start = color_swap_channels_pal(colors.a[rand_below_pal(4)], moby->x67 >> 1);
            s32 end = color_swap_channels_pal(0x4FFF, moby->x67 >> 1);
            particle_spawn_smoke_puff(&moby->position, &direction, start, end, 37, 50, 120, 1);
            pvars->smoke_count++;
        } else {
            particle_spawn_smoke_puff(&moby->position, &direction, colors.a[rand_below_pal(4)], 0x4FFF, 37, 50, 120, 1);
            pvars->smoke_count++;
        }
    }
    moby->xF0 = angle_add_pal(moby->xF0, pvars->spin_x);
    moby->pitch = angle_add_pal(moby->pitch, pvars->spin_y);
    if (pvars->collides != 0) {
        vu0_q old = moby->position;
        vec_add(&moby->position, &moby->position, &pvars->velocity);
        if (coll_test_line(&old, &moby->position, 0x1000, moby, 0)) {
            pvars->velocity = vector_reflect_off_plane(pvars->velocity, coll_normal);
            pvars->velocity = vu0_resize_at(&pvars->velocity, length_of(pvars->velocity) * 0.76f);
        }
    } else {
        moby->position = add_to(pvars->velocity, moby->position);
    }
    pvars->velocity = moby_gravity_move_point(moby, pvars->velocity, 0.00584f);
    if (vector_any_component_below(moby->position, 0.0f)) {
        moby_delete_pal(moby);
        return;
    }
    fade_frames = pvars->lifetime / 4;
    if (pvars->frames_left < fade_frames) {
        moby->scale = pvars->base_scale * (f32)pvars->frames_left / (f32)fade_frames;
    }
    if (timer_tick_short(&pvars->frames_left) || moby->x31 == 0) {
        moby_delete_pal(moby);
    }
}
