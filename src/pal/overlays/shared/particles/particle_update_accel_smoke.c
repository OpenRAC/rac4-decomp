/* cflags: @divpad -mvu0-use-vf0-vf6 -fno-gcse */
/* PAL counterpart of func_L00_00618F18. */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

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

extern void platform_carry_point(vu0_q *, vu0_q *, s32);
extern u32 color_mix_pal(u32, u32, f32);
extern f32 math_square_pal(f32);
extern s32 timer_tick_short(s16 *);
extern void particle_free(Particle *);

/* Moves a smoke particle by its acceleration direction and eased velocity, spins it and blends colour and size;
 * when its life ends it runs a short second phase that fades it out and frees it. */
void particle_update_accel_smoke(Particle *p) {
    Motion *m = &p->motion;
    f32 *by = &m->vx;
    vu0_q movement, acceleration, velocity, impulse, direction, vz, vxy, az, axy;
    s32 rgb, alpha, mode, spin;
    f32 accelStart, accelEnd, sizeStartScale, sizeEndScale, sizeStart, sizeEnd, speed, fraction, accelLength;

    axy = vu0_load_pair(m->ax, m->ay);
    az = vu0_load_pair(m->az, 0);
    acceleration = vu0_join(axy, az);
    vxy = vu0_load_pair(by[0], by[1]);
    vz = vu0_load_pair(by[2], 0);
    velocity = vu0_join(vxy, vz);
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

    platform_carry_point(&p->position, &p->position, 0);
    fraction = 1.0f - (f32)p->life / (f32)m->life;
    if (mode == 0) {
        p->color = color_mix_pal(0x103080, rgb, fraction) | (alpha << 24);
        p->size = sizeStart + (sizeEnd - sizeStart) * fraction;
        accelLength = accelStart + (accelEnd - accelStart) * fraction;
        {
            f32 eased = math_square_pal(fraction);

            movement = vu0_scale_xyz(velocity, vu0_float_x(speed * eased));
        }
    } else {
        f32 fade = math_square_pal(fraction);
        accelLength = accelEnd;
        movement = vu0_scale_xyz(velocity, vu0_float_x(speed));
        p->color = rgb | ((s32)((f32)alpha - (f32)alpha * fade) << 24);
    }
    direction = acceleration;
    impulse = vu0_resize_copy(direction, accelLength);
    p->position = vu0_add_xyz(movement, vu0_add_xyz(p->position, impulse));
    p->angle += spin;
    if (timer_tick_short(&p->life)) {
        if (mode == 0) {
            m->life = 0x11;
            m->flags |= 1;
            p->life = 0x11;
        } else {
            particle_free(p);
        }
    }
}
