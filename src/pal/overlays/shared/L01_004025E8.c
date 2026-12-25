/* cflags: @divpad -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q f0;
    vu0_q f10;
    vu0_q f20;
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
    f32 f20;
    u8 pad24[4];
    s32 f28;
    s32 f2C;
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
    u8 fB;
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
    SmokeData f20;
    vu0_q f30;
} Smoke;

typedef struct {
    u8 pad0[0xD4];
    u8 *fD4;
} Sprites;

extern Game D_001721E0;
extern Camera D_00230380__pal[];
extern s32 D_00222C50__pal[2];
extern s32 D_00223AD0;
extern Sprites D_00298A58__pal;
extern Trail D_003A6320__pal;

extern Player *func_00511CC0(s32);
extern s32 func_004545C0(vu0_q *, u8 *, f32, f32 *);
extern void func_L01_00404FC8(void *, f32);
extern void func_L01_0059B2A0(Moby *, vu0_q, vu0_q *, f32, f32, s32, s32, s32, f32, f32, f32, f32, f32, s32, s32, s32, s32, u8, s32);
extern f32 func_00454208(f32, f32);
extern vu0_q func_L00_005EEBD0(f32, f32);
extern f32 func_00472EB8(f32, f32);
extern f32 func_00472F10(f32, f32);
extern f32 func_00454328(f32, f32);
extern vu0_q func_004FF8C0(void *, f32, f32, f32);
extern Smoke *func_00492E68(vu0_q *, f32, f32, f32, s32, f32, vu0_q *, u32, s32);
extern Smoke *func_00494418(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern vu0_q func_0047B5F8(vu0_q, s32);
extern s32 func_00472E70(s32, s32);
extern s32 func_00472E40(s32);
extern void func_00432E90(Trail *, s32);
extern u8 *func_00414308(vu0_q *, vu0_q *, s32, s32, s32, s32);

/* The angle from one point to another, seen from above. */
static __inline__ f32 yaw_to(vu0_q from, vu0_q to) {
    return func_00454208(vec_x(to) - vec_x(from), vec_y(to) - vec_y(from));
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

/* Spawns the pieces of a large explosion: shakes the cameras that see it, then smoke, fire and dark smoke around a point
   nearer to the camera, a trail burst, and three to seven pieces that fly off. Levels 2 to 4 spawn fewer.
   up is read before it is set, as on the disc ($fp): func_0047B5F8's result is not kept. drift is too (the slot 0x100): only
   its w is left. */
void func_L01_004025E8(Moby *moby, vu0_q *normal, s32 level) {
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
    for (i = 0; i < D_001721E0.players; i++) {
        Player *player = func_00511CC0(i);

        if (player != NULL && player->view != NULL) {
            s32 result = func_004545C0(&sphere, player->view->f3C0, 48.0f, &distance);

            if (result == 1) {
                if (seen < result) seen = result;
                D_00230380__pal[i].f20 = 0.1f;
                D_00230380__pal[i].f28 = 0x21;
                D_00230380__pal[i].f2C = 0;
                if (distance < nearest) {
                    nearest = distance;
                }
            }
        }
    }
    if (seen == 1) {
        func_L01_00404FC8(moby->vars, nearest);
    }
    func_L01_0059B2A0(moby, *(vu0_q *)D_00222C50__pal, &moby->pos, 0.0f, 0.0f, 0, 0, 0, 0.0f, 0.0f, 9.0f, 0.0f, 20.0f, -1, 0, 0, -1, 0, 0x80801);
    step = subbed(D_00230380__pal[0].pos, moby->pos);
    step = vu0_resize_own(step, 0.5f);
    centre = vu0_add_xyz(moby->pos, step);
    eye = &D_00230380__pal[0].pos;
    point = centre;
    moby->pos = point;
    yaw = yaw_to(point, *eye);
    count = 20;
    switch (level) {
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

        place = vu0_add_xyz(centre, func_L00_005EEBD0(0.0f, 1.0f));
        spin = -spin;
        speed = func_00472EB8(0.0200000014f, 0.0400000028f);
        pitch = func_00472F10(0.0f, 1.3962634f);
        direction = func_004FF8C0(&D_00223AD0, speed, func_00454328(yaw, func_00472F10(0.0f, 1.5707964f)), pitch);
        smoke = func_00492E68(&place, 0.0f, 1.0f, 1.01f, spin, 315000.0f, &direction, 0x7F60A0FF, 1);
        if (smoke != NULL) {
            SmokeData *data;
            f32 amount;

            smoke->fA = (func_00472E70(0x28, 0x46) * 5 + 2) / 6;
            smoke->f9 = 0x44;
            data = &smoke->f20;
            data->f4 = 3;
            amount = (func_00472E70(1, 10) * 5 + 2) / 6;
            smoke->f30 = weighed(smoke->f30, vu0_w_float(amount));
            data->fA = 0x40;
            data->fB = smoke->fA;
        }
    }
    count = 32;
    switch (level) {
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
        s32 turn = func_00472F10(2.0f, 5.0f);
        s32 life = func_00472E70(0x32, 0x50);
        f32 size;
        f32 rise;
        f32 speed;
        f32 angle;
        Smoke *flame;

        spot = vu0_add_xyz(centre, func_L00_005EEBD0(0.0f, 0.1f));
        size = func_00472EB8(0.35f, 0.75f);
        speed = func_00472EB8(4.0f, 8.0f);
        angle = func_00454328(yaw, func_00472F10(0.0f, 1.3962634f));
        drift = vu0_set_xyz(drift, at_angle(angle, speed * 0.0200000014f));
        rise = func_00472EB8(0.0f, 12.0f) * 0.0200000014f;
        drift = lifted_to(drift, vu0_float_x(rise));
        func_00494418(&spot, v, (life * 5 + 2) / 6, 0x7F7F7F, turn, 0x7F, 0x7F, size * 210000.0f, 2100.0f, 0.00584000023f, 1);
        offset = func_L00_005EEBD0(0.0f, 0.1f);
        second = added(spot, offset);
        func_00494418(&second, v, (life * 5 + 2) / 6, 0x7F7F7F, -turn, 0x7F, 0x7F, size * 210000.0f, 2100.0f, 0.00584000023f, 1);
        size *= 6.0f;
        flame = func_00494418(&spot, v, (life * 5 + 2) / 6, 0x202080, -(turn * 2), 0x30, 0x30, size * 210000.0f, 4200.0f, 0.00584000023f, 1);
        if (flame != NULL) {
            flame->f2 = *D_00298A58__pal.fD4;
        }
    }
    offset = subbed(D_00230380__pal[0].pos, centre);
    set_unit(&toward, offset);
    offset = toward;
    nearer = vu0_add_xyz(centre, offset);
    count = 20;
    switch (level) {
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

        func_0047B5F8(up, 0);
        rise = scaled(up, -(func_00472EB8(0.2f, 3.0f) * 0.0200000014f));
        life = (func_00472E70(0x5A, 0xB4) * 5 + 2) / 6;
        turn = func_00472F10(1.0f, 2.0f);
        size = func_00472EB8(0.5f, 1.5f) * 210000.0f;
        lifted = vu0_add_xyz(nearer, func_L00_005EEBD0(0.0f, 0.75f));
        smoke = func_00492E68(&lifted, 0.0f, 1.0f, 1.01f, turn, size, &rise, 0x7F202020, 1);
        if (smoke != NULL) {
            SmokeData *data;
            f32 amount;

            smoke->fA = life;
            smoke->f3 = 0x44;
            smoke->f9 = 0x44;
            data = &smoke->f20;
            amount = (func_00472E70(7, 0xF) * 5 + 2) / 6;
            smoke->f30 = weighed(smoke->f30, vu0_w_float(amount));
            data->f4 = 3;
            data->fA = 0x7F;
            data->fB = smoke->fA;
        }
    }
    {
        Trail trail;

        trail = D_003A6320__pal;
        trail.f38 = func_00472EB8(0.4f, 1.0f);
        trail.f34 = 1.0f;
        trail.f74 = 1.4f;
        trail.f20 = *normal;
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
        point = trail.f0 = moby->pos;
        func_00432E90(&trail, 5);
        pieces = func_00472E70(3, 7);
        for (part = 0; part < pieces; part++) {
            vu0_q velocity;
            u32 basis = (u32)moby->basis;
            s32 mode;
            u8 *piece;

            velocity = vu0_scale_xyz(*(vu0_q *)D_00222C50__pal, vu0_lit_x(0.00400000066f));
            velocity = sized(*(vu0_q *)(basis + 0x20), vu0_float_x(func_00472EB8(3.0f, 7.0f) * 0.0200000014f));
            velocity = sized(*(vu0_q *)(basis + 0x10), vu0_float_x(func_00472EB8(5.0f, -5.0f) * 0.0200000014f));
            velocity = vu0_scale_xyz(*normal, vu0_lit_x(0.100000009f));
            mode = func_00472E40(3) ? 0 : 2;
            piece = func_00414308(&moby->pos, &velocity, func_00472E70(0x64, 0x7D), mode, 0, 1);
            if (piece != NULL) {
                *(f32 *)(piece + 0x70) *= func_00472EB8(0.75f, 1.25f);
            }
        }
    }
}
