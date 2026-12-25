/* Not matching yet: SIZE ours 3004 / disc 3016 (tools/try_func.py func_L01_00401BD8 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf8 -fno-gcse */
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

extern Game D_00172160;
extern Camera D_00230280[];
extern s32 D_00222B50[2];
extern s32 D_002239D0;
extern Sprites D_00298958;
extern Trail D_003A6320;

extern Player *func_00510BE8(s32);
extern s32 func_00453DA8(vu0_q *, u8 *, f32, f32 *);
extern void func_L01_00404550(void *, f32);
extern void func_L01_00596F78(Moby *, vu0_q, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, s32,
                              s32, s32, s32);
extern f32 func_004539F0(f32, f32);
extern vu0_q func_L00_005EC1D0(f32, f32);
extern f32 func_004725D8(f32, f32);
extern f32 func_00472630(f32, f32);
extern f32 func_00453B10(f32, f32);
extern vu0_q func_004FE850(void *, f32, f32, f32);
extern Smoke *func_00492368(vu0_q *, f32, f32, f32, f32, s32, vu0_q *, u32, s32);
extern Smoke *func_00493888(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern vu0_q func_0047ACC0(vu0_q, s32);
extern s32 func_00472590(s32, s32);
extern s32 func_00472560(s32);
extern void func_004329D8(Trail *, s32);
extern u8 *func_00414308(vu0_q *, vu0_q *, s32, s32, s32, s32);

static __inline__ f32 yaw_to(vu0_q from, vu0_q to) {
    return func_004539F0(vec_x(to) - vec_x(from), vec_y(to) - vec_y(from));
}

static __inline__ vu0_q level_direction(f32 angle, f32 length) {
    f32 pair[2];
    vu0_q lanes;
    s32 vf15;
    f32 x, y;

    lanes = vu0_call_c60(angle, vf15);
    y = vec_x(lanes);
    x = vec_y(lanes);
    pair[0] = y;
    pair[1] = x;
    return vu0_join(vu0_quad_floats(x * length, y * length), vu0_pair_const_q(0, 0));
}

static __inline__ void scale_by(vu0_q *v, vu0_q factor) {
    *v = vu0_scale_xyz(*v, factor);
}

/* Spawns the pieces of a large explosion: shakes the cameras that see it, then smoke, fire and dark smoke around a point
   nearer to the camera, a trail burst, and three to seven pieces that fly off. Levels 2 to 4 spawn fewer. */
void func_L01_00401BD8(Moby *moby, vu0_q *normal, s32 level) {
    vu0_q sphere;
    f32 distance;
    vu0_q place;
    vu0_q direction;
    vu0_q drift;
    vu0_q spot;
    vu0_q second;
    vu0_q toward;
    vu0_q step;
    vu0_q centre;
    vu0_q nearer;
    vu0_q lifted;
    vu0_q up;
    f32 nearest = 1024.0f;
    f32 yaw;
    s32 seen = -1;
    s32 i;
    u32 count;
    u32 n;
    s32 pieces;
    s32 spin;

    sphere = moby->pos;
    sphere = vu0_set_w(sphere, vu0_w_const(0x4000));
    for (i = 0; i < D_00172160.players; i++) {
        Player *player = func_00510BE8(i);

        if (player != NULL && player->view != NULL) {
            s32 result = func_00453DA8(&sphere, player->view->f3C0, 48.0f, &distance);

            if (result == 1) {
                if (seen < 1) seen = result;
                D_00230280[i].f28 = 0x28;
                D_00230280[i].f20 = 0.1f;
                D_00230280[i].f2C = 0;
                if (distance < nearest) {
                    nearest = distance;
                }
            }
        }
    }
    if (seen == 1) {
        func_L01_00404550(moby->vars, nearest);
    }
    func_L01_00596F78(moby, *(vu0_q *)D_00222B50, &moby->pos, 0, 0, 0, -1, 0, 0.0f, 0.0f, 0.0f, 0.0f, 9.0f, 0.0f, 20.0f,
                      0, -1, 0, 0x80801);
    step = vu0_sub_xyz(D_00230280[0].pos, moby->pos); step = vu0_resize_at(&step, 0.5f);
    centre = vu0_add_xyz(moby->pos, step);
    moby->pos = centre;
    yaw = yaw_to(moby->pos, D_00230280[0].pos);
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
    if (count != 0) {
        n = count;
        do {
        f32 speed;
        f32 pitch;
        Smoke *smoke;

        place = vu0_add_xyz(centre, func_L00_005EC1D0(0.0f, 1.0f));
        spin = -spin;
        speed = func_004725D8(0.016666668f, 0.033333335f);
        pitch = func_00472630(0.0f, 1.3962634f);
        direction = func_004FE850(&D_002239D0, speed, func_00453B10(yaw, func_00472630(0.0f, 1.5707964f)), pitch);
        smoke = func_00492368(&place, 0.0f, 1.0f, 1.01f, 315000.0f, spin, &direction, 0x7F60A0FF, 1);
        if (smoke != NULL) {
            SmokeData *data;
            f32 amount;

            smoke->fA = func_00472590(0x28, 0x46);
            smoke->f9 = 0x44;
            data = &smoke->f20;
            data->f4 = 3;
            amount = func_00472590(1, 10);
            smoke->f30 = vu0_set_w(smoke->f30, vu0_w_float(amount));
            data->fA = 0x40;
            data->fB = smoke->fA;
        }
        } while (--n != 0);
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
    if (count != 0) {
        n = count;
        do {
        s32 turn = func_00472630(2.0f, 5.0f);
        s32 life = func_00472590(0x32, 0x50);
        f32 size;
        f32 big;
        f32 speed;
        f32 angle;
        Smoke *flame;

        spot = vu0_add_xyz(centre, func_L00_005EC1D0(0.0f, 0.1f));
        size = func_004725D8(0.35f, 0.75f);
        big = size * 210000.0f;
        speed = func_004725D8(4.0f, 8.0f);
        angle = func_00453B10(yaw, func_00472630(0.0f, 1.3962634f));
        speed *= 0.016666668f;
        drift = vu0_set_xyz(drift, level_direction(angle, speed));
        drift = vu0_set_z(drift, vu0_float_x(func_004725D8(0.0f, 12.0f) * 0.016666668f));
        func_00493888(&spot, &drift, life, 0x7F7F7F, turn, 0x7F, 0x7F, big, 2100.0f, 0.004055556f, 1);
        second = vu0_add_xyz(spot, func_L00_005EC1D0(0.0f, 0.1f));
        func_00493888(&second, &drift, life, 0x7F7F7F, -turn, 0x7F, 0x7F, big, 2100.0f, 0.004055556f, 1);
        turn *= 2;
        size *= 6.0f;
        flame = func_00493888(&spot, &drift, life, 0x202080, -turn, 0x30, 0x30, size * 210000.0f, 4200.0f, 0.004055556f, 1);
        if (flame != NULL) {
            flame->f2 = *D_00298958.fD4;
        }
        } while (--n != 0);
    }
    toward = vu0_sub_xyz(D_00230280[0].pos, centre);
    vu0_normalize(&toward);
    nearer = vu0_add_xyz(centre, toward);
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
    if (count != 0) {
        n = count;
        do {
        vu0_q rise;
        s32 life;
        s32 turn;
        f32 size;
        Smoke *smoke;

        func_0047ACC0(up, 0);
        rise = vu0_scale_xyz(up, vu0_float_x(-(func_004725D8(0.2f, 3.0f) * 0.016666668f)));
        life = func_00472590(0x5A, 0xB4);
        turn = func_00472630(1.0f, 2.0f);
        size = func_004725D8(0.5f, 1.5f) * 210000.0f;
        lifted = vu0_add_xyz(nearer, func_L00_005EC1D0(0.0f, 0.75f));
        smoke = func_00492368(&lifted, 0.0f, 1.0f, 1.01f, size, turn, &rise, 0x7F202020, 1);
        if (smoke != NULL) {
            SmokeData *data;
            f32 amount;

            smoke->fA = life;
            smoke->f3 = 0x44;
            smoke->f9 = 0x44;
            data = &smoke->f20;
            amount = func_00472590(7, 0xF);
            smoke->f30 = vu0_set_w(smoke->f30, vu0_w_float(amount));
            data->f4 = 3;
            data->fA = 0x7F;
            data->fB = smoke->fA;
        }
        } while (--n != 0);
    }
    {
        Trail trail;

        trail = D_003A6320;
        trail.f38 = func_004725D8(0.4f, 1.0f);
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
        trail.f0 = moby->pos;
        func_004329D8(&trail, 5);
        pieces = func_00472590(3, 7);
        for (i = 0; i < pieces; i++) {
            vu0_q velocity;
            vu0_q *v = &velocity;
            u32 basis = (u32)moby->basis;
            vu0_q a;
            vu0_q b;
            s32 mode;
            u8 *piece;

            velocity = *(vu0_q *)D_00222B50;
            scale_by(&velocity, vu0_lit_x(0.002777778f));
            a = *(vu0_q *)(basis + 0x20);
            velocity = vu0_scale_xyz(a, vu0_float_x(func_004725D8(3.0f, 7.0f) * 0.016666668f));
            b = *(vu0_q *)(basis + 0x10);
            velocity = vu0_scale_xyz(b, vu0_float_x(func_004725D8(5.0f, -5.0f) * 0.016666668f));
            velocity = vu0_scale_xyz(*normal, vu0_lit_x(0.083333336f));
            mode = func_00472560(3) ? 0 : 2;
            piece = func_00414308(&moby->pos, v, func_00472590(0x78, 0x96), mode, 0, 1);
            if (piece != NULL) {
                *(f32 *)(piece + 0x70) *= func_004725D8(0.75f, 1.25f);
            }
        }
    }
}
