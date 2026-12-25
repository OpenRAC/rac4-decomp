/* cflags: -mvu0-use-vf0-vf3 @divpad */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q velocity;
    s32 start;
    s32 end;
    s16 life;
    u8 mode;
} Spark;

typedef struct {
    u8 f0;
    u8 blend;
    u8 texture;
    u8 render;
    s32 color;
    u8 angle;
    u8 kind;
    s16 life;
    f32 size;
    vu0_q position;
    Spark spark;
} Particle;

typedef struct {
    s32 f0;
    s32 f4;
    u8 pad8[2];
    u8 fA;
    u8 fB;
    u8 padC[4];
    vu0_q f10;
} Sub;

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
    Sub f20;
} Smoke;

extern vu0_q D_00239860[];
extern struct { s32 v; } D_L00_0021E788;
extern void func_004EEDC8__pal(vu0_q *, vu0_q *, s32);
extern s32 func_004416B0(vu0_q *, vu0_q *, s32, u8 *, s32);
extern s32 func_00454480(s32, s32, f32);
extern f32 func_00472EB8(f32, f32);
extern s32 func_00472E40(s32);
extern f32 func_00472F10(f32, f32);
extern void func_00493BD0(vu0_q *, f32, f32, s32, s32);
extern vu0_q func_0047B5F8(vu0_q, s32);
extern Smoke *func_00492E68(vu0_q *, f32, f32, f32, f32, s32, vu0_q *, s32, s32);
extern s32 func_00453D20(s16 *);
extern s32 func_L00_00698B90(vu0_q, f32);
extern void func_004915B0(Particle *);

/* Update of a falling spark particle: it falls while its colour fades; where its path hits something it stops,
 * grows, brightens its colour and makes a ripple or five smoke puffs. Freed when its life or size runs out. */
void func_L00_0061C968(Particle *p) {
    Spark *s;
    vu0_q next;
    s32 hit;

    if (p == 0) {
        return;
    }
    s = &p->spark;
    func_004EEDC8__pal(&p->position, &p->position, 0);
    p->size += -120.00001f;
    {
        vu0_q velocity = s->velocity;

        next = vu0_add_xyz(p->position, velocity);
    }
    hit = func_004416B0(&p->position, &next, 2, 0, 0) != 0;
    {
        f32 t;
        t = (f32)p->life / (f32)s->life;
        p->color = func_00454480(s->start, s->end, 1.0f - t);
    }
    if (((f32 *)&s->velocity)[0] != 0.0f || ((f32 *)&s->velocity)[1] != 0.0f || ((f32 *)&s->velocity)[2] != 0.0f) {
        if (hit) {
            u8 r, g, b;
            u32 alpha;
            u8 max_channel;
            f32 scale;
            s32 color;
            p->position = D_00239860[0];
            qzero(&s->velocity);
            color = p->color;
            p->size += p->size;
            g = color >> 8;
            alpha = (u32)color >> 24;
            b = color >> 16;
            r = *(u8 *)&p->color;
            if (g < r) {
                max_channel = b < r ? r : b;
            } else {
                max_channel = b < g ? g : b;
            }
            scale = 255.0f / (f32)max_channel;
            s->start = (alpha << 24) | ((s32)((f32)(s32)b * scale) << 16) | ((s32)((f32)(s32)g * scale) << 8) |
                       (s32)((f32)(s32)r * scale);
            s->life = p->life;
            switch (s->mode) {
            case 0:
                break;
            case 1: {
                vu0_q spawn;
                vu0_q *pos = &spawn;
                f32 size;
                spawn = p->position;
                spawn = vu0_add_z(spawn, vu0_const_x(0x3C23D70A));
                size = func_00472EB8(0.01f, 0.15f);
                func_00493BD0(pos, size, 5250.0f, 0, ((func_00472E40(6) + 20) << 24) | 0xFF8040);
                break;
            }
            case 2: {
                vu0_q spawn, puff;
                vu0_q *pos = &spawn;
                vu0_q *vel = &puff;
                s32 i, spin;
                Smoke *q;
                f32 speed, size;
                spawn = p->position;
                spawn = vu0_add_z(spawn, vu0_const_x(0x3CA3D70A));
                for (i = 0; i < 5; i++) {
                    speed = func_00472EB8(0.1f, 0.2f);
                    puff = vu0_scale_xyz(func_0047B5F8(p->position, 1), vu0_float_x(-(speed * 0.020000001f)));
                    spin = func_00472F10(1.0f, 2.0f);
                    size = func_00472EB8(0.15f, 0.25f) * 210000.0f;
                    q = func_00492E68(pos, 0.0f, 1.0f, 1.01f, size, spin, vel, 0x7F202020, 0);
                    if (q) {
                        Sub *e = &q->f20;
                        q->f3 = 0x44;
                        q->fA.s = 75;
                        q->f9 = 0x44;
                        q->f20.f10 = vu0_set_w(q->f20.f10, vu0_w_bits(0x40800000));
                        e->f4 = 3;
                        e->fA = 48;
                        e->fB = q->fA.b;
                    }
                }
                break;
            }
            }
        } else {
            p->position = next;
            if (D_L00_0021E788.v) {
                vu0_q dir, step;
                f32 accel;

                step = dir = func_0047B5F8(p->position, 0);
                accel = ((f32 *)&s->velocity)[3];
                if (accel != 0.0f) {
                    dir = vu0_from_quad(vu0_float_x(-accel));
                    step = vu0_scale_xyz(step, dir);
                    s->velocity = vu0_add_xyz(s->velocity, step);
                } else {
                    dir = vu0_scale_xyz(dir, vu0_const_x(0x3C14A2BA));
                    s->velocity = vu0_add_xyz(s->velocity, dir);
                }
            } else {
                f32 accel = ((f32 *)&s->velocity)[3];
                if (accel != 0.0f) {
                    ((f32 *)&s->velocity)[2] += accel;
                } else {
                    ((f32 *)&s->velocity)[2] += -0.009072f;
                }
            }
        }
    }
    if (func_00453D20(&p->life) || p->size < 0.0f || func_L00_00698B90(next, 0.01f)) {
        func_004915B0(p);
    } else {
        p->angle--;
    }
}
