/* cflags: @divpad -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    vu0_q position;
    vu0_q f10;
    vu0_q normal;
    f32 f30;
    f32 f34;
    f32 f38;
    s16 f3C;
    s16 f3E;
    s16 f40;
    s16 f42;
    s16 f44;
    s16 f46;
    s16 f48;
    s16 f4A;
    f32 f4C;
    f32 f50;
    s32 pad54[3];
    u32 f60;
    u32 f64;
    u32 f68;
    s32 f6C;
    s16 f70;
    s16 f72;
    f32 f74;
    s32 pad78[2];
} Trail;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[0x8C];
    void *vars;
    u8 padB0[0x10];
    vu0_q basis[3];
} Moby;

typedef struct {
    u8 pad0[0x3C0];
    u8 f3C0[1];
} View;

typedef struct {
    u8 pad0[0x2EFC];
    View *view;
} Player;

typedef struct {
    vu0_q pos;
    u8 pad10[0x10];
    f32 shake_amplitude;
    u8 pad24[4];
    s32 shake_frames;
    s32 shake_elapsed;
    u8 pad30[0x440];
} Camera;

typedef struct {
    s32 pad0[5];
    s32 players;
} Game;

typedef struct {
    s32 f0;
    s32 f4;
    u8 pad8[2];
    u8 fA;
    u8 life_frames;
    u8 padC[4];
} SmokeData;

typedef struct {
    u8 pad0[2];
    u8 f2;
    u8 f3;
    u8 pad4[5];
    u8 f9;
    s16 fA;
    u8 padC[0x14];
    SmokeData extra_record;
    vu0_q f30;
} Smoke;

typedef struct {
    u8 pad0[0xD4];
    u8 *fD4;
} Sprites;

extern Game online_session_state_pal;
extern Camera D_00230380__pal[];
extern s32 D_00222C50__pal[2];
extern s32 D_00223AD0;
extern Sprites D_00298A58__pal;
extern Trail D_003A6320__pal;

extern Player *local_hero_get_pal(s32);
extern s32 view_classify_sphere_depth(vu0_q *, u8 *, f32, f32 *);
extern void blast_fog_flash_start(void *, f32);
extern void explosion_spawn_full(Moby *, vu0_q, vu0_q *, f32, f32, s32, s32, s32, f32, f32, f32, f32, f32, s32, s32, s32, s32, u8, s32);
extern f32 math_atan2_pal(f32, f32);
extern vu0_q vector_random_components_in_range(f32, f32);
extern f32 rand_range_pal(f32, f32);
extern f32 rand_range_signed_pal(f32, f32);
extern f32 angle_add_pal(f32, f32);
extern vu0_q vector_from_angles_pal(void *, f32, f32, f32);
extern Smoke *particle_spawn_drifting_smoke(vu0_q *, f32, f32, f32, s32, f32, vu0_q *, u32, s32);
extern Smoke *particle_spawn_falling_flame(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern vu0_q gravity_get_direction(vu0_q, s32);
extern s32 rand_int_pal(s32, s32);
extern s32 rand_below_pal(s32);
extern void shatter_explosion_spawn_simple(Trail *, s32);
extern u8 *func_00414308(vu0_q *, vu0_q *, s32, s32, s32, s32);

/* The angle from one point to another, seen from above. */
static __inline__ f32 yaw_to(vu0_q from, vu0_q to) {
    return math_atan2_pal(vec_x(to) - vec_x(from), vec_y(to) - vec_y(from));
}

/* The level vector of a length at an angle. */
static __inline__ vu0_q at_angle(f32 angle, f32 length) {
    f32 pair[2];
    s32 vf15;
    vu0_q lanes = vu0_call_c60(angle, vf15);

    pair[0] = vec_x(lanes);
    pair[1] = vec_x(__builtin_prot3w(lanes));
    return vu0_join(vu0_quad_floats(pair[1] * length, pair[0] * length), vu0_pair_const_q(0, 0));
}

/* Sets a vector to the unit vector of v. */
static __inline__ void set_unit(vu0_q *unit, vu0_q v) {
    s32 acc;

    *unit = v;
    vu0_normalize_sum(unit, vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc));
}

/* A vector times a factor. */
static __inline__ void scale_to(vu0_q *r, vu0_q v, f32 factor) {
    *r = vu0_scale_xyz(v, vu0_float_x(factor));
}

static __inline__ vu0_q scaled(vu0_q v, f32 factor) {
    vu0_q r;

    scale_to(&r, v, factor);
    return r;
}

/* The sum of two vectors. */
static __inline__ void add_to(vu0_q *r, const vu0_q *a, const vu0_q *b) {
    *r = vu0_add_xyz(*a, *b);
}

static __inline__ vu0_q added(vu0_q a, vu0_q b) {
    vu0_q r;

    add_to(&r, &a, &b);
    return r;
}

/* The difference of two vectors. */
static __inline__ void sub_to(vu0_q *r, const vu0_q *a, const vu0_q *b) {
    *r = vu0_sub_xyz(*a, *b);
}

static __inline__ vu0_q subbed(vu0_q a, vu0_q b) {
    vu0_q r;

    sub_to(&r, &a, &b);
    return r;
}

/* A vector with another w. */
static __inline__ void weigh_to(vu0_q *r, const vu0_q *a, const vu0_q *b) {
    *r = vu0_set_w(*a, *b);
}

static __inline__ vu0_q weighed(vu0_q a, vu0_q b) {
    vu0_q r;

    weigh_to(&r, &a, &b);
    return r;
}

/* A vector with another z. */
static __inline__ void lift_to(vu0_q *r, const vu0_q *a, const vu0_q *b) {
    *r = vu0_set_z(*a, *b);
}

static __inline__ vu0_q lifted_to(vu0_q a, vu0_q b) {
    vu0_q r;

    lift_to(&r, &a, &b);
    return r;
}

/* A vector times a factor in a vector. */
static __inline__ void size_to(vu0_q *r, const vu0_q *a, const vu0_q *b) {
    *r = vu0_scale_xyz(*a, *b);
}

static __inline__ vu0_q sized(vu0_q a, vu0_q b) {
    vu0_q r;

    size_to(&r, &a, &b);
    return r;
}

/* Spawns the burst of a large explosion: shakes cameras that see it, emits smoke, fire and dark
   smoke around a point moved towards the camera, a trail burst and three to seven debris pieces.
   Higher levels spawn fewer. */
void big_blast_burst_spawn(Moby *moby, vu0_q *normal, s32 detail_level) {
    vu0_q sphere;
    f32 distance;
    vu0_q place;
    vu0_q direction;
    vu0_q spot;
    vu0_q drift;
    vu0_q second;
    vu0_q toward;
    vu0_q step;
    vu0_q centre;
    vu0_q point;
    vu0_q nearer;
    vu0_q lifted;
    vu0_q up;
    f32 nearest = 1024.0f;
    f32 yaw;
    s32 seen = -1;
    s32 i;
    s32 j;
    s32 k;
    s32 n;
    s32 part;
    vu0_q offset;
    vu0_q *eye;
    s32 count;
    s32 pieces;
    s32 spin;

    sphere = moby->pos;
    sphere = weighed(sphere, vu0_w_const(0x4000));
    for (i = 0; i < online_session_state_pal.players; i++) {
        Player *player = local_hero_get_pal(i);

        if (player != NULL && player->view != NULL) {
            s32 result = view_classify_sphere_depth(&sphere, player->view->f3C0, 48.0f, &distance);

            if (result == 1) {
                if (seen < result) seen = result;
                D_00230380__pal[i].shake_amplitude = 0.1f;
                D_00230380__pal[i].shake_frames = 0x21;
                D_00230380__pal[i].shake_elapsed = 0;
                if (distance < nearest) {
                    nearest = distance;
                }
            }
        }
    }
    if (seen == 1) {
        blast_fog_flash_start(moby->vars, nearest);
    }
    explosion_spawn_full(moby, *(vu0_q *)D_00222C50__pal, &moby->pos, 0.0f, 0.0f, 0, 0, 0, 0.0f, 0.0f, 9.0f, 0.0f, 20.0f, -1, 0, 0, -1, 0, 0x80801);
    step = subbed(D_00230380__pal[0].pos, moby->pos);
    step = vu0_resize_own(step, 0.5f);
    centre = vu0_add_xyz(moby->pos, step);
    eye = &D_00230380__pal[0].pos;
    point = centre;
    moby->pos = point;
    yaw = yaw_to(point, *eye);
    count = 20;
    switch (detail_level) {
    case 2:
        count = 10;
        break;
    case 3:
        count = 5;
        break;
    case 4:
        count = 1;
        break;
    }
    spin = 1;
    for (j = 0; j < count; j++) {
        f32 speed;
        f32 pitch;
        Smoke *smoke;

        place = vu0_add_xyz(centre, vector_random_components_in_range(0.0f, 1.0f));
        spin = -spin;
        speed = rand_range_pal(0.0200000014f, 0.0400000028f);
        pitch = rand_range_signed_pal(0.0f, 1.3962634f);
        direction = vector_from_angles_pal(&D_00223AD0, speed, angle_add_pal(yaw, rand_range_signed_pal(0.0f, 1.5707964f)), pitch);
        smoke = particle_spawn_drifting_smoke(&place, 0.0f, 1.0f, 1.01f, spin, 315000.0f, &direction, 0x7F60A0FF, 1);
        if (smoke != NULL) {
            SmokeData *data;
            f32 amount;

            smoke->fA = (rand_int_pal(0x28, 0x46) * 5 + 2) / 6;
            smoke->f9 = 0x44;
            data = &smoke->extra_record;
            data->f4 = 3;
            amount = (rand_int_pal(1, 10) * 5 + 2) / 6;
            smoke->f30 = weighed(smoke->f30, vu0_w_float(amount));
            data->fA = 0x40;
            data->life_frames = smoke->fA;
        }
    }
    count = 32;
    switch (detail_level) {
    case 2:
        count = 16;
        break;
    case 3:
        count = 8;
        break;
    case 4:
        count = 2;
        break;
    }
    for (k = 0; k < count; k++) {
        vu0_q *v = &drift;
        s32 turn = rand_range_signed_pal(2.0f, 5.0f);
        s32 life = rand_int_pal(0x32, 0x50);
        f32 size;
        f32 rise;
        f32 speed;
        f32 angle;
        Smoke *flame;

        spot = vu0_add_xyz(centre, vector_random_components_in_range(0.0f, 0.1f));
        size = rand_range_pal(0.35f, 0.75f);
        speed = rand_range_pal(4.0f, 8.0f);
        angle = angle_add_pal(yaw, rand_range_signed_pal(0.0f, 1.3962634f));
        drift = vu0_set_xyz(drift, at_angle(angle, speed * 0.0200000014f));
        rise = rand_range_pal(0.0f, 12.0f) * 0.0200000014f;
        drift = lifted_to(drift, vu0_float_x(rise));
        particle_spawn_falling_flame(&spot, v, (life * 5 + 2) / 6, 0x7F7F7F, turn, 0x7F, 0x7F, size * 210000.0f, 2100.0f, 0.00584000023f, 1);
        offset = vector_random_components_in_range(0.0f, 0.1f);
        second = added(spot, offset);
        particle_spawn_falling_flame(&second, v, (life * 5 + 2) / 6, 0x7F7F7F, -turn, 0x7F, 0x7F, size * 210000.0f, 2100.0f, 0.00584000023f, 1);
        size *= 6.0f;
        flame = particle_spawn_falling_flame(&spot, v, (life * 5 + 2) / 6, 0x202080, -(turn * 2), 0x30, 0x30, size * 210000.0f, 4200.0f, 0.00584000023f, 1);
        if (flame != NULL) {
            flame->f2 = *D_00298A58__pal.fD4;
        }
    }
    offset = subbed(D_00230380__pal[0].pos, centre);
    set_unit(&toward, offset);
    offset = toward;
    nearer = vu0_add_xyz(centre, offset);
    count = 20;
    switch (detail_level) {
    case 2:
        count = 10;
        break;
    case 3:
        count = 5;
        break;
    case 4:
        count = 1;
        break;
    }
    for (n = 0; n < count; n++) {
        vu0_q rise;
        s32 life;
        s32 turn;
        f32 size;
        Smoke *smoke;

        gravity_get_direction(up, 0);
        rise = scaled(up, -(rand_range_pal(0.2f, 3.0f) * 0.0200000014f));
        life = (rand_int_pal(0x5A, 0xB4) * 5 + 2) / 6;
        turn = rand_range_signed_pal(1.0f, 2.0f);
        size = rand_range_pal(0.5f, 1.5f) * 210000.0f;
        lifted = vu0_add_xyz(nearer, vector_random_components_in_range(0.0f, 0.75f));
        smoke = particle_spawn_drifting_smoke(&lifted, 0.0f, 1.0f, 1.01f, turn, size, &rise, 0x7F202020, 1);
        if (smoke != NULL) {
            SmokeData *data;
            f32 amount;

            smoke->fA = life;
            smoke->f3 = 0x44;
            smoke->f9 = 0x44;
            data = &smoke->extra_record;
            amount = (rand_int_pal(7, 0xF) * 5 + 2) / 6;
            smoke->f30 = weighed(smoke->f30, vu0_w_float(amount));
            data->f4 = 3;
            data->fA = 0x7F;
            data->life_frames = smoke->fA;
        }
    }
    {
        Trail trail;

        trail = D_003A6320__pal;
        trail.f38 = rand_range_pal(0.4f, 1.0f);
        trail.f34 = 1.0f;
        trail.f74 = 1.4f;
        trail.normal = *normal;
        trail.f30 = 10.0f;
        trail.f42 = 0x23;
        trail.f40 = 0x2D;
        trail.f70 = 2;
        trail.f4C = 0.45f;
        trail.f4A = 0xF;
        trail.f48 = 0x28;
        trail.f3E = 0xA;
        trail.f3C = 0xF;
        trail.f50 = 2.0f;
        /* FAKEMATCH: point is not read again. cse.c keeps point apart from centre in the block above (one lq for the store and
         * the angle) only if the last mention of point in the function comes behind the last one of centre. */
        point = trail.position = moby->pos;
        shatter_explosion_spawn_simple(&trail, 5);
        pieces = rand_int_pal(3, 7);
        for (part = 0; part < pieces; part++) {
            vu0_q velocity;
            u32 basis = (u32)moby->basis;
            s32 mode;
            u8 *piece;

            velocity = vu0_scale_xyz(*(vu0_q *)D_00222C50__pal, vu0_lit_x(0.00400000066f));
            velocity = sized(*(vu0_q *)(basis + 0x20), vu0_float_x(rand_range_pal(3.0f, 7.0f) * 0.0200000014f));
            velocity = sized(*(vu0_q *)(basis + 0x10), vu0_float_x(rand_range_pal(5.0f, -5.0f) * 0.0200000014f));
            velocity = vu0_scale_xyz(*normal, vu0_lit_x(0.100000009f));
            mode = rand_below_pal(3) ? 0 : 2;
            piece = func_00414308(&moby->pos, &velocity, rand_int_pal(0x64, 0x7D), mode, 0, 1);
            if (piece != NULL) {
                *(f32 *)(piece + 0x70) *= rand_range_pal(0.75f, 1.25f);
            }
        }
    }
}
