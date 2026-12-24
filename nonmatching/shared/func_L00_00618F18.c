/* Not matching yet: BYTES 267/800 (tools/try_func.py func_L00_00618F18 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"

typedef struct {
    f32 ax, ay, az;
    u8 color;
    u8 flags;
    u8 life;
    u8 speed;
    f32 vx, vy, vz;
    u8 accelStart;
    u8 accelEnd;
    u8 sizeStart;
    u8 sizeEnd;
} Motion;

typedef struct {
    u8 pad0[4];
    u32 color;
    u8 angle;
    u8 pad9;
    s16 life;
    f32 size;
    vu0_q position;
    Motion motion;
} Particle;

extern void func_004EDD90(vu0_q *, vu0_q *, s32);
extern u32 func_00453C68(u32, u32, f32);
extern f32 func_00473AE0(f32);
extern s32 func_00453508(s16 *);
extern void func_00490AC8(Particle *);

/* The low halves of two quadwords as one vector. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* A vector scaled to a length; a zero vector stays zero. */
static __inline__ vu0_q resize(vu0_q v, f32 length) {
    vu0_q r, product, weight, sum, scale;
    vu0_q saved[2];
    s32 any;

    weight = vu0_ones();
    scale = vu0_move_x(length);
    r = vu0_copy(v);
    product = vu0_square(r);
    sum = vu0_sum_slot_xyz(product, weight, &saved[0]);
    __asm__("vrsqrt Q, %1x, %2x\n\tqmfc2.ni %0, %2" : "=r"(any) : "j"(scale), "j"(sum));
    saved[0] = sum;
    if (any) {
        __asm__("vwaitq" : : );
        r = vu0_copy(v);
        __asm__("vmulq.xyz %0, %0, Q" : "+j"(r));
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(r));
    }
    return r;
}

/* Moves a smoke particle by its acceleration direction and eased velocity, spins it and blends colour and size;
 * when its life ends it runs a short second phase that fades it out and frees it. */
void func_L00_00618F18(Particle *p) {
    Motion *m = &p->motion;
    f32 *by = &m->vx;
    vu0_q copy[1];
    vu0_q movement, acceleration, velocity, impulse;
    s32 rgb, alpha, mode, spin;
    f32 accelStart, accelEnd, sizeStartScale, sizeEndScale, sizeStart, sizeEnd, speed, fraction, accelLength;

    acceleration = join(vu0_load_pair(m->ax, m->ay), vu0_load_pair(m->az, 0));
    velocity = join(vu0_load_pair(by[0], by[1]), vu0_load_pair(by[2], 0));
    copy[0] = velocity;
    sizeStartScale = (f32)m->sizeStart * 0.0078125f;
    sizeEndScale = (f32)m->sizeEnd * 0.0078125f;
    accelStart = (f32)m->accelStart * 0.0078125f;
    accelEnd = (f32)m->accelEnd * 0.0078125f;
    rgb = m->color & 15;
    rgb = rgb | ((rgb << 16) | (rgb << 8));
    alpha = (m->color >> 4) | 0x70;
    spin = m->flags >> 4;
    mode = m->flags & 15;
    speed = (f32)m->speed * 0.0078125f;
    sizeStart = sizeStartScale * 210000.0f;
    sizeEnd = sizeEndScale * 210000.0f;

    func_004EDD90(&p->position, &p->position, 0);
    fraction = 1.0f - (f32)p->life / (f32)m->life;
    if (mode == 0) {
        p->color = func_00453C68(0x103080, rgb, fraction) | (alpha << 24);
        p->size = sizeStart + (sizeEnd - sizeStart) * fraction;
        accelLength = accelStart + (accelEnd - accelStart) * fraction;
        {
            f32 eased = func_00473AE0(fraction);

            movement = vu0_scale_xyz(copy[0], vu0_float_x(speed * eased));
        }
    } else {
        f32 fade = func_00473AE0(fraction);
        accelLength = accelEnd;
        movement = vu0_scale_xyz(velocity, vu0_float_x(speed));
        p->color = rgb | ((s32)((f32)alpha - (f32)alpha * fade) << 24);
    }
    impulse = resize(vu0_from_quad(acceleration), accelLength);
    p->position = vu0_add_xyz(movement, vu0_add_xyz(p->position, impulse));
    p->angle += spin;
    if (func_00453508(&p->life)) {
        if (mode == 0) {
            m->life = 0x14;
            m->flags |= 1;
            p->life = 0x14;
        } else {
            func_00490AC8(p);
        }
    }
}
