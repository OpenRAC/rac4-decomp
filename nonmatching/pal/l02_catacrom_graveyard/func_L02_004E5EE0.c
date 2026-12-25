/* cflags: -mvu0-use-vf0-vf2 */
/* PAL near miss. MATCH, only with the code marked FAKEMATCH.
 * Check: python3 tools/check_func.py --version pal func_L02_004E5EE0 nonmatching/pal/l02_catacrom_graveyard/func_L02_004E5EE0.c --diff */
#include "common.h"
#include "vu0.h"

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[0xF];
    u8 f30;
    u8 f31;
    u16 f32_;
} Moby;

typedef struct Scene {
    u8 pad0[0x74];
    s32 frame;
    u8 pad78[0x178];
    Moby *f1F0;
    Moby *f1F4;
    Moby *f1F8;
    u8 pad1FC[0xC];
    Moby *f208;
    u8 pad20C[0x10];
    Moby *f21C;
    Moby *f220;
} Scene;

extern Scene D_0023C280;
/* Sixteen bytes; declared with 8, so that its address is one `la` (lui and addiu side by side on the disc). */
extern s32 D_002226D0[2];
extern vu0_q D_0022CF00[];
extern u8 D_002226A0[8];

extern void func_L02_004E51B8(void *, s32, vu0_q, s32);
extern s32 func_0041B550(vu0_q, f32, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                         s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern void func_0047EDF8(Moby *, vu0_q *, s32, s32);
extern f32 func_00454208(f32, f32);
extern f32 func_00472F10(f32, f32);
extern f32 func_00454328(f32, f32);
extern void func_00495548(vu0_q *, vu0_q *, s32);
extern Moby *func_0046C1F0(s32, s32);
extern void func_0047BC58(Moby *, s32, vu0_q, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32, s32, s32);
extern void func_0046C6B0(Moby *);
extern void func_0046D258(void *, s32, vu0_q *);
extern f32 func_00472EB8(f32, f32);
extern void func_00492D48(vu0_q *, vu0_q *, s32, s32, s32, f32);
extern void func_L01_00555640(u8 *, vu0_q, vu0_q, f32, f32, f32, s32, s32, s32, s32, s32);

static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/*
 * vu0_lit_x for a constant that stays in its loop. FAKEMATCH: li.s does not touch vf0. The clobber only makes the asm a
 * PARALLEL, which the global pass leaves in place; without it the constant is set in front of the loop. vu0_lit_x_once
 * does the same through HI, but there it waits for the vcallms.
 */
#define lit_x_apart(value)                                              \
    __extension__({                                                     \
        vu0_q x_;                                                       \
        __asm__("li.s %0, %1" : "=r"(x_) : "F"((f32)(value)) : "vf0");  \
        x_;                                                             \
    })

/* A place two units above another one. */
static __inline__ vu0_q lifted(vu0_q pos) {
    return vu0_add_xyz(join(vu0_xy_const(0, 0), vu0_z_const(0x40000000)), pos);
}

/* A direction in the plane, 0.08 long. */
static __inline__ vu0_q heading(f32 angle, f32 *lanes) {
    s32 vf15;

    vu0_sin_cos(angle, lanes, vf15);
    return vu0_join(vu0_quad_floats(lanes[1] * 0.080000006f, lanes[0] * 0.080000006f), vu0_pair_const_q(0, 0));
}

/* Points a speed along an angle. */
static __inline__ void set_heading(vu0_q *speed, f32 angle, f32 *lanes) {
    *speed = vu0_set_xyz(*speed, heading(angle, lanes));
}

static __inline__ vu0_q vector(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

/* A small random drift, never downwards. */
static __inline__ vu0_q jitter(f32 x) {
    f32 y = func_00472EB8(-0.01f, 0.01f) * 0.020000001f;
    f32 z = func_00472EB8(0.0f, 0.01f) * 0.020000001f;

    return vector(x, y, z);
}

/* The effects of a scene, by its frame: shots, bursts, smoke and sparks. */
void func_L02_004E5EE0(void) {
    vu0_q points[40];
    Moby *moby;
    s32 i, n;

    if (D_0023C280.frame == 0x525) {
        func_L02_004E51B8(D_0023C280.f208, 0, lifted(D_0023C280.f21C->pos), 15);
    }

    if (D_0023C280.frame == 0x531) {
        func_0041B550(lifted(D_0023C280.f21C->pos), 1.0f, 0.0f, 1, 25, 20, 0, 20, 45, 2, 0.0f, 2.0f, 1, 1, 1, 0, 1, 0, 0x80800, 0, 0x88EEF7,
                      0xEEEEEE, 0x4007FF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F7F7F7F, 0x28EEEEEE, 0x303030, 0, 0, 0, *(vu0_q *)D_002226D0);
        moby = D_0023C280.f21C;
        /* The empty countdown over the array is on the disc. */
        for (n = 39; n != -1; n--) {
        }
        func_0047EDF8(moby, points, 40, -1);
        for (i = 0; i < 40; i++) {
            f32 lanes[2];
            vu0_q speed; /* w is read unset, as on the disc */
            vu0_q *motion;
            vu0_q point;
            f32 angle;
            vu0_q eye = D_0022CF00[0];
            vu0_q pos = moby->pos;

            angle = func_00454208(vec_x(eye) - vec_x(pos), vec_y(eye) - vec_y(pos));
            func_00472F10(1.0f, 2.0f);
            point = points[i];
            angle = func_00454328(angle, func_00472F10(0.0f, -1.5707964f));
            motion = &speed;
            set_heading(motion, angle, lanes);
            speed = vu0_set_z(speed, lit_x_apart(0.09f));
            func_00495548(&point, motion, 187);
        }
    }

    if (D_0023C280.frame == 0x2A3) {
        func_L02_004E51B8(D_0023C280.f220, 0, lifted(D_0023C280.f1F0->pos), 0);
    }

    if (D_0023C280.frame == 0x2AB) {
        Moby *moby;
        vu0_q velocity;
        vu0_q flat = vu0_xy_const(0, 0);
        vu0_q place = join(flat, vu0_z_const(0x40000000));

        place = vu0_add_xyz(place, D_0023C280.f1F0->pos);
        func_0041B550(place, 1.0f, 0.0f, 0, 15, 15, 15, 15, 30, 3, 0.0f, 2.0f, 0, 1, 0, 0, 0, 0, 0x800, 0, 0xF78E38,
                      0xF76300, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, *(vu0_q *)D_002226D0);
        moby = func_0046C1F0(0x2130, 0x80);
        velocity = vu0_scale_xyz(join(flat, vu0_z_const(0x3DCCCCCD)), vu0_const_x(0x3DCCCCCE));
        if (moby == NULL) {
            return;
        }
        moby->f31 = 1;
        moby->f30 = 0xFF;
        moby->f32_ = 0xFF;
        moby->pos = place;
        moby->state = 0;
        func_0047BC58(moby, 0xFF, velocity, 1.0f, 4.0f, 1.0f, 2.0f, 0xFF, -1.0f, -1.0f, 180, 0, 0, 35, 1.0f, 1.0f, 0, 3, 0, 10);
        func_0046C6B0(moby);
    }

    if (D_0023C280.frame == 0x18C) {
        func_L02_004E51B8(D_0023C280.f220, 0, lifted(D_0023C280.f1F4->pos), 45);
    }

    if (D_0023C280.frame == 0x1B1) {
        Moby *moby;
        vu0_q velocity;
        vu0_q flat = vu0_xy_const(0, 0);
        vu0_q place = join(flat, vu0_z_const(0x40000000));

        place = vu0_add_xyz(place, D_0023C280.f1F4->pos);
        func_0041B550(place, 1.0f, 0.0f, 0, 15, 15, 15, 15, 30, 3, 0.0f, 2.0f, 0, 1, 0, 0, 0, 0, 0x800, 0, 0xF78E38,
                      0xF76300, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, *(vu0_q *)D_002226D0);
        moby = func_0046C1F0(0x2130, 0x80);
        velocity = vu0_scale_xyz(join(flat, vu0_z_const(0x3DCCCCCD)), vu0_const_x(0x3DCCCCCE));
        if (moby == NULL) {
            return;
        }
        moby->f31 = 1;
        moby->f30 = 0xFF;
        moby->f32_ = 0xFF;
        moby->pos = place;
        moby->state = 0;
        func_0047BC58(moby, 0xFF, velocity, 1.0f, 4.0f, 1.0f, 2.0f, 0xFF, -1.0f, -1.0f, 180, 0, 0, 35, 1.0f, 1.0f, 0, 3, 0, 10);
        func_0046C6B0(moby);
    }

    if (D_0023C280.frame == 0x169) {
        func_L02_004E51B8(D_0023C280.f220, 0, lifted(D_0023C280.f1F8->pos), 45);
    }

    if (D_0023C280.frame == 0x183) {
        Moby *moby;
        vu0_q velocity;
        vu0_q flat = vu0_xy_const(0, 0);
        vu0_q place = join(flat, vu0_z_const(0x40000000));

        place = vu0_add_xyz(place, D_0023C280.f1F8->pos);
        func_0041B550(place, 1.0f, 0.0f, 0, 15, 15, 15, 15, 30, 3, 0.0f, 2.0f, 0, 1, 0, 0, 0, 0, 0x800, 0, 0xF78E38,
                      0xF76300, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, *(vu0_q *)D_002226D0);
        moby = func_0046C1F0(0x2130, 0x80);
        velocity = vu0_scale_xyz(join(flat, vu0_z_const(0x3DCCCCCD)), vu0_const_x(0x3DCCCCCE));
        if (moby == NULL) {
            return;
        }
        moby->f31 = 1;
        moby->f30 = 0xFF;
        moby->f32_ = 0xFF;
        moby->pos = place;
        moby->state = 0;
        func_0047BC58(moby, 0xFF, velocity, 1.0f, 4.0f, 1.0f, 2.0f, 0xFF, -1.0f, -1.0f, 180, 0, 0, 35, 1.0f, 1.0f, 0, 3, 0, 10);
        func_0046C6B0(moby);
    }

    if (D_0023C280.frame >= 857 && D_0023C280.frame < 1000) {
        vu0_q point, drift;

        func_0046D258(D_0023C280.f220, 0, &point);
        drift = jitter(func_00472EB8(-0.01f, 0.01f) * 0.020000001f);
        func_00492D48(&point, &drift, 0x40404040, 0, 42, 40000.0f);
    }

    if (D_0023C280.frame >= 1334 && D_0023C280.frame < 1450) {
        vu0_q point, drift;

        func_0046D258(D_0023C280.f208, 0, &point);
        drift = jitter(func_00472EB8(-0.01f, 0.01f) * 0.020000001f);
        func_00492D48(&point, &drift, 0x40404040, 0, 42, 40000.0f);
    }

    if (D_0023C280.frame >= 1001 && D_0023C280.frame < 1083) {
        vu0_q point, drift;

        func_0046D258(D_0023C280.f220, 0, &point);
        point = vu0_add_xyz(join(vu0_pair_const_q(0, 0), vu0_pair_const_q(0x3D23D70A, 0)), point);
        {
            f32 x = func_00472EB8(0.25f, 0.75f) * 0.020000001f;
            f32 y = func_00472EB8(-0.01f, 0.01f) * 0.020000001f;
            f32 z = func_00472EB8(0.0f, 0.01f) * 0.020000001f;

            drift = vector(x, y, z);
        }
        func_00492D48(&point, &drift, 0x40404040, 0, 42, 40000.0f);
    }

    {
        vu0_q point, spray;

        func_0046D258(D_0023C280.f1F0, 0, &point);
        point = vu0_add_xyz(join(vu0_pair_const_q(0, 0), vu0_pair_const_q(0x3E19999A, 0)), point);
        spray = join(vu0_xy_const(0x3CF5C28F, 0), vu0_z_const(0x3CF5C28F));
        if (D_0023C280.frame == 0x2B8) {
            func_L01_00555640(D_002226A0, point, vu0_neg_xyz(spray), 0.05f, 0.020000001f, 0.0f, 10, 12, 25, 0x40003CFF, 0);
        }
        if (D_0023C280.frame == 0x2DA) {
            func_L01_00555640(D_002226A0, point, spray, 0.05f, 0.020000001f, 0.0f, 10, 12, 25, 0x40003CFF, 0);
        }
        if (D_0023C280.frame == 0x2F6) {
            func_L01_00555640(D_002226A0, point, vu0_neg_xyz(spray), 0.05f, 0.002f, 0.0f, 5, 12, 25, 0x40003CFF, 0);
        }
    }
}
