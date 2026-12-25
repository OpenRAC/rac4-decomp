/* cflags: @divpad -mvu0-use-vf0-vf4 */
/* PAL near miss. BYTES 63/3120 (33 words differ).
 * Check: python3 tools/check_func.py --version pal func_L01_004025E8 nonmatching/pal/shared/func_L01_004025E8.c --diff */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q position;
    vu0_q f10;
    vu0_q direction;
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
    u8 pad54[0x1C];
    s16 f70;
    u8 pad72[2];
    f32 f74;
    u8 pad78[8];
} TrailEffect;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    u8 *vars;
    u8 padB0[0x10];
    vu0_q basis[3];
} Moby;

typedef struct {
    u8 pad0[0x14];
    s32 count;
} Game;

typedef struct {
    vu0_q position;
    u8 pad10[0x10];
    f32 f20;
    u8 pad24[4];
    s32 f28;
    s32 f2C;
    u8 pad30[0x440];
} View;

typedef struct {
    u8 pad0[0x2EFC];
    u8 *view;
} Hero;

typedef struct {
    s32 f0;
    s32 f4;
    u8 pad8[2];
    u8 fA;
    u8 fB;
    u8 padC[4];
    vu0_q f10;
} Growth;

typedef struct {
    u8 pad0[3];
    u8 f3;
    u8 pad4[5];
    u8 f9;
    union {
        s16 s;
        u8 b;
    } fA;
    u8 padC[0x14];
    Growth f20;
} Smoke;

typedef struct {
    u8 pad0[0xD4];
    u8 *sprite;
} Sprites;

extern Game D_001721E0;
extern View D_00230380[];
extern s32 D_00222C50[2];
extern s32 D_00223220;
extern Sprites D_00298A58;
extern TrailEffect D_003A6320;

extern u8 *func_00414308(vu0_q *, vu0_q *, s32, s32, s32, s32);
extern void func_00432E90(TrailEffect *, s32);
extern f32 func_00454208(f32, f32);
extern f32 func_00454328(f32, f32);
extern s32 func_004545C0(vu0_q *, u8 *, f32, f32 *);
extern s32 func_00472E40(s32);
extern s32 func_00472E70(s32, s32);
extern f32 func_00472EB8(f32, f32);
extern f32 func_00472F10(f32, f32);
extern vu0_q func_0047B5F8(vu0_q, s32);
extern Smoke *func_00492E68(vu0_q *, f32, f32, f32, s32, f32, vu0_q *, s32, s32);
extern u8 *func_00494418(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern vu0_q func_004FF8C0(void *, f32, f32, f32);
extern Hero *func_00511CC0(s32);
extern vu0_q func_L00_005EEBD0(f32, f32);
extern void func_L01_00404FC8(u8 *, f32);
extern void func_L01_0059B2A0(Moby *, vu0_q, vu0_q *, f32, f32, s32, s32, s32, f32, f32, f32, f32, f32, s32, s32, s32, s32, u8, s32);

/* x, y and z of a vector: (cos, sin, 0) of an angle times a length. */
static __inline__ void set_ahead(vu0_q *out, f32 angle, f32 length) {
    f32 pair[2];
    f32 s, c;
    s32 vf15;
    vu0_q lanes;

    lanes = vu0_call_c60(angle, vf15);
    s = pair[0] = vec_x(lanes);
    c = pair[1] = vec_x(__builtin_prot3w(lanes));
    *out = vu0_set_xyz(*out, vu0_join(vu0_quad_floats(c * length, s * length), vu0_pair_const(0, 0)));
}

/* A number of ticks at 60 per second in frames at 50. */
#define FRAMES(ticks) (((ticks) * 5 + 2) / 6)

/* The explosion of a shot: smoke, sparks and a trail burst toward the camera, and three to seven pieces.
   With more players on the screen (detail) there are fewer particles. */
void func_L01_004025E8(Moby *moby, vu0_q *direction, s32 detail) {
    vu0_q origin;
    f32 angle;

    {
        vu0_q center = moby->position;
        f32 distance;
        s32 best = -1;
        f32 nearest = 1024.0f;
        s32 i;

        center = vu0_set_w(center, vu0_w_bits(0x40000000));
        for (i = 0; i < D_001721E0.count; i++) {
            Hero *hero = func_00511CC0(i);

            if (hero && hero->view) {
                s32 seen = func_004545C0(&center, hero->view + 0x3C0, 48.0f, &distance);

                if (seen == 1) {
                    if (seen > best) {
                        best = seen;
                    }
                    D_00230380[i].f20 = 0.1f;
                    D_00230380[i].f28 = 0x21;
                    D_00230380[i].f2C = 0;
                    if (distance < nearest) {
                        nearest = distance;
                    }
                }
            }
        }
        if (best == 1) {
            func_L01_00404FC8(moby->vars, nearest);
        }
    }
    func_L01_0059B2A0(moby, *(vu0_q *)D_00222C50, &moby->position, 0.0f, 0.0f, 0, 0, 0, 0.0f, 0.0f, 9.0f, 0.0f, 20.0f, -1, 0, 0, -1, 0, 0x80801);
    {
        vu0_q step = vu0_resize_own(vu0_sub_xyz(D_00230380[0].position, moby->position), 0.5f);

        origin = moby->position;
        origin = vu0_add_xyz(origin, step);
    }
    moby->position = origin;
    angle = func_00454208(vec_x(D_00230380[0].position) - vec_x(origin), vec_y(D_00230380[0].position) - vec_y(origin));
    {
        s32 sign;
        s32 count;
        s32 i;
        vu0_q position;
        vu0_q velocity;

        count = 20;
        switch (detail) {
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
        sign = 1;
        for (i = 0; i < count; i++) {
            f32 speed;
            f32 pitch;
            Smoke *smoke;
            vu0_q offset = func_L00_005EEBD0(0.0f, 1.0f);

            sign = -sign;
            position = vu0_add_xyz(origin, offset);
            speed = func_00472EB8(0.020000001f, 0.040000003f);
            pitch = func_00472F10(0.0f, 1.3962634f);
            velocity = func_004FF8C0(&D_00223220, speed, func_00454328(angle, func_00472F10(0.0f, 1.5707964f)), pitch);
            smoke = func_00492E68(&position, 0.0f, 1.0f, 1.01f, sign, 315000.0f, &velocity, 0x7F60A0FF, 1);
            if (smoke) {
                Growth *growth = &smoke->f20;
                f32 delay;

                smoke->fA.s = FRAMES(func_00472E70(40, 70));
                smoke->f9 = 0x44;
                growth->f4 = 3;
                delay = (f32)FRAMES(func_00472E70(1, 10));
                smoke->f20.f10 = vu0_set_w(smoke->f20.f10, vu0_w_float(delay));
                growth->fA = 0x40;
                growth->fB = smoke->fA.b;
            }
        }
    }
    {
        vu0_q velocity;
        vu0_q position;
        vu0_q beside;
        s32 count;
        s32 i;

        count = 32;
        switch (detail) {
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
        for (i = 0; i < count; i++) {
            s32 spin = (s32)func_00472F10(2.0f, 5.0f);
            s32 life = func_00472E70(50, 80);
            vu0_q offset = func_L00_005EEBD0(0.0f, 0.1f);
            f32 scale;
            f32 speed;
            f32 rise;
            u8 *spark;

            position = vu0_add_xyz(origin, offset);
            scale = func_00472EB8(0.35f, 0.75f);
            speed = func_00472EB8(4.0f, 8.0f);
            set_ahead(&velocity, func_00454328(angle, func_00472F10(0.0f, 1.3962634f)), speed * 0.020000001f);
            rise = func_00472EB8(0.0f, 12.0f) * 0.020000001f;
            velocity = vu0_set_z(velocity, vu0_float_x(rise));
            life = FRAMES(life);
            func_00494418(&position, &velocity, life, 0x7F7F7F, spin, 0x7F, 0x7F, scale * 210000.0f, 2100.0f, 0.00584f, 1);
            offset = func_L00_005EEBD0(0.0f, 0.1f);
            beside = vu0_add_xyz(position, offset);
            func_00494418(&beside, &velocity, life, 0x7F7F7F, -spin, 0x7F, 0x7F, scale * 210000.0f, 2100.0f, 0.00584f, 1);
            spark = func_00494418(&position, &velocity, life, 0x202080, -(spin * 2), 0x30, 0x30, scale * 6.0f * 210000.0f, 4200.0f, 0.00584f, 1);
            if (spark) {
                spark[2] = *D_00298A58.sprite;
            }
        }
    }
    {
        vu0_q toward = vu0_sub_xyz(D_00230380[0].position, origin);
        vu0_q front;
        vu0_q position;
        vu0_q velocity;
        vu0_q away;
        s32 count;
        s32 i;

        vu0_normalize(&toward);
        front = vu0_add_xyz(origin, toward);
        count = 20;
        switch (detail) {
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
        for (i = 0; i < count; i++) {
            s32 life;
            s32 spin;
            f32 size;
            vu0_q offset;
            Smoke *smoke;

            func_0047B5F8(away, 0);
            velocity = vu0_scale_xyz(away, vu0_float_x(-(func_00472EB8(0.2f, 3.0f) * 0.020000001f)));
            life = FRAMES(func_00472E70(90, 180));
            spin = (s32)func_00472F10(1.0f, 2.0f);
            size = func_00472EB8(0.5f, 1.5f) * 210000.0f;
            offset = func_L00_005EEBD0(0.0f, 0.75f);
            position = vu0_add_xyz(front, offset);
            smoke = func_00492E68(&position, 0.0f, 1.0f, 1.01f, spin, size, &velocity, 0x7F202020, 1);
            if (smoke) {
                Growth *growth = &smoke->f20;
                f32 delay;

                smoke->fA.s = life;
                smoke->f3 = 0x44;
                smoke->f9 = 0x44;
                delay = (f32)FRAMES(func_00472E70(7, 15));
                smoke->f20.f10 = vu0_set_w(smoke->f20.f10, vu0_w_float(delay));
                growth->f4 = 3;
                growth->fA = 0x7F;
                growth->fB = smoke->fA.b;
            }
        }
    }
    {
        TrailEffect trail = D_003A6320;

        trail.f38 = func_00472EB8(0.4f, 1.0f);
        trail.f34 = 1.0f;
        trail.f74 = 1.4f;
        trail.direction = *direction;
        trail.f30 = 10.0f;
        trail.f42 = 0x23;
        trail.f40 = 0x2D;
        trail.f70 = 2;
        trail.f4C = 0.45f;
        trail.f48 = 0x28;
        trail.f3E = 10;
        trail.f4A = 15;
        trail.f3C = 15;
        trail.f50 = 2.0f;
        trail.position = moby->position;
        func_00432E90(&trail, 5);
    }
    {
        s32 count = func_00472E70(3, 7);
        s32 i;

        for (i = 0; i < count; i++) {
            vu0_q velocity;
            u32 basis = (u32)moby->basis;
            vu0_q a;
            vu0_q b;
            s32 mode;
            u8 *piece;

            velocity = vu0_scale_xyz(*(vu0_q *)D_00222C50, vu0_lit_x(0.0040000007f));
            a = *(vu0_q *)(basis + 0x20);
            velocity = vu0_scale_xyz(a, vu0_float_x(func_00472EB8(3.0f, 7.0f) * 0.020000001f));
            b = *(vu0_q *)(basis + 0x10);
            velocity = vu0_scale_xyz(b, vu0_float_x(func_00472EB8(5.0f, -5.0f) * 0.020000001f));
            velocity = vu0_scale_xyz(*direction, vu0_lit_x(0.10000001f));
            mode = func_00472E40(3) ? 0 : 2;
            piece = func_00414308(&moby->position, &velocity, func_00472E70(100, 125), mode, 0, 1);
            if (piece) {
                *(f32 *)(piece + 0x70) *= func_00472EB8(0.75f, 1.25f);
            }
        }
    }
}
