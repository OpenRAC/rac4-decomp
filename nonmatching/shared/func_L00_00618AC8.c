/* Not matching yet: BYTES 25/436 (tools/try_func.py func_L00_00618AC8 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) { return pcpyld_asm(zw, xy); }

typedef struct {
    s32 x, y, z;
    s32 color;
    u8 spin;
    u8 total;
    u8 alpha;
    u8 phase;
    f32 start;
    f32 end;
    f32 speed;
} Data;

typedef struct {
    u8 pad0[4];
    s32 color;
    u8 angle;
    u8 pad9;
    s16 life;
    f32 size;
    vu0_q position;
    Data data;
} Particle;

extern s32 D_0021EDB0[];
extern void func_004EDD90(void *, void *, s32);
extern s32 func_00453C68(s32, s32, f32);
extern f32 func_00473AE8(f32);
extern f32 func_00473AE0(f32);
extern s32 func_00453508(s16 *);
extern void func_00490AC8(Particle *);

static __inline__ vu0_q mul(vu0_q v, f32 k) {
    return vu0_scale_xyz(v, vu0_float_x(k));
}
static __inline__ vu0_q mul2(vu0_q v, f32 k, f32 e) {
    return vu0_scale_xyz(v, vu0_float_x(k * e));
}
static __inline__ vu0_q mulp(vu0_q *v, f32 *k) {
    return vu0_scale_xyz(*v, vu0_load_x(*k));
}

/* Grows and changes colour while its movement eases out, then fades and frees itself. */
void func_L00_00618AC8(Particle *p) {
    Data *d = &p->data;
    vu0_q value = join(vu0_load_pair(d->x, d->y), vu0_load_pair(d->z, D_0021EDB0));
    vu0_q velocity[1];
    vu0_q step;
    f32 age;

    velocity[0] = value;
    func_004EDD90(&p->position, &p->position, 0);
    age = 1.0f - (f32)p->life / (f32)d->total;
    if (d->phase == 0) {
        p->color = func_00453C68(0x103080, d->color, age) | (d->alpha << 24);
        p->size = d->start + (d->end - d->start) * age;
        {
        f32 e = func_00473AE8(age);
        step = vu0_scale_xyz(vu0_from_quad(value), vu0_float_x(d->speed * e));
        }
    } else {
        f32 fade = func_00473AE0(age);
        f32 alpha = d->alpha;
        p->color = d->color | ((s32)(alpha - alpha * fade) << 24);
        step = vu0_scale_xyz(velocity[0], vu0_load_x(d->speed));
    }
    p->position = vu0_add_xyz(step, p->position);
    p->angle += d->spin;
    if (func_00453508(&p->life)) {
        if (d->phase == 0) {
            d->phase = 1;
            d->total = 20;
            p->life = 20;
        } else {
            func_00490AC8(p);
        }
    }
}
