/* Not matching yet: BYTES 156/576 (tools/try_func.py func_L00_0061A860 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"

typedef struct {
    f32 speed;
    f32 width;
    f32 endFactor;
    s16 maxLife;
} Vars;

typedef struct {
    u8 pad0[4];
    u32 color;
    u8 fade;
    u8 pad9;
    s16 life;
    u32 color2;
    vu0_q head;
    vu0_q tail;
    Vars vars;
} Particle;

extern s32 func_00453508(s16 *);
extern void func_00490AC8(Particle *);
extern f32 D_0021EDC0;
extern void func_004EDD90(vu0_q *, vu0_q *, s32);

/* Blends a streak's width over its life, moves its head and tail along it and fades it out. */
void func_L00_0061A860(Particle *p) {
    Vars *vars = &p->vars;
    vu0_q step;
    f32 t;

    if (func_00453508(&p->life) != 0) {
        func_00490AC8(p);
        return;
    }
    t = (f32)p->life / (f32)vars->maxLife;
    t = vars->endFactor + (1.0f - vars->endFactor) * t;
    p->head = vu0_set_w(p->head, vu0_upper((u64)vu0_bits(vars->width * t) << 32));
    p->vars.speed -= 0.0097222226f;
    step = vu0_sub_xyz(p->head, p->tail);
    step = vu0_set_w(step, vu0_w_bits(0));
    step = vu0_resize_copy(step, p->vars.speed);
    p->head = vu0_add_xyz(p->head, step);
    step = vu0_resize_copy(step, vars->speed * D_0021EDC0);
    p->tail = vu0_add_xyz(p->tail, step);
    func_004EDD90(&p->head, &p->head, 0);
    func_004EDD90(&p->tail, &p->tail, 0);
    if (p->life < p->fade) {
        s32 alpha = (s32)((f32)p->life / (f32)p->fade * 127.0f) << 24;
        p->color = alpha | (p->color & 0xFFFFFF);
        p->color2 = alpha | (p->color2 & 0xFFFFFF);
    }
}
