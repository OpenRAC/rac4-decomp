/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

typedef struct {
    vu0_q velocity;
    f32 red;
    f32 green;
    f32 blue;
    f32 alpha;
} Vars;

typedef struct {
    u8 f0;
    u8 blend;
    u8 texture;
    u8 render;
    u32 color;
    u8 angle;
    u8 kind;
    s16 life;
    f32 size;
    vu0_q position;
    Vars vars;
} Particle;

extern vu0_q D_0023EB60[];
extern s32 func_00441088(vu0_q *, vu0_q *, s32, void *, s32);
extern s32 func_00453508(s16 *);
extern u32 func_00476450(f32, f32, f32, f32);
extern void func_00490AC8(Particle *);
extern s32 func_L00_006953D8(vu0_q, f32);

/* Flies, falls and bounces to a stop as a cooling spark while its colour fades. */
void func_L00_00612DC8(Particle *p) {
    Vars *vars;
    vu0_q next;

    if (p != 0) {
        vars = &p->vars;
        vars->alpha += 0.0f;
        p->size += -100.0f;
        next = vu0_add_xyz(p->position, p->vars.velocity);
        if (vu0_moved(p->vars.velocity, vu0_zero_r(), vu0_const_x(0))) {
            if (func_00441088(&p->position, &next, 2, p, 0)) {
                p->position = D_0023EB60[0];
                qzero(&p->vars.velocity);
                p->size += p->size;
            } else {
                f32 fall;

                p->position = next;
                fall = vec_w(p->vars.velocity);
                if (fall != 0.0f) {
                    p->vars.velocity = vu0_add_z(p->vars.velocity, vu0_float_x(fall));
                } else {
                    p->vars.velocity = vu0_add_z(p->vars.velocity, vu0_const_x(0xBBCE703B));
                }
            }
        }
        if (vars->alpha <= 0.0f || func_00453508(&p->life) || p->size < 0.0f || func_L00_006953D8(next, 0.01f)) {
            func_00490AC8(p);
            return;
        }
        vars->red += -0.01f;
        if (vars->red < 0.0f) {
            vars->red = 0.0f;
        }
        vars->green += -0.03001f;
        if (vars->green < 0.0f) {
            vars->green = 0.0f;
        }
        vars->blue += -0.05f;
        if (vars->blue < 0.0f) {
            vars->blue = 0.0f;
        }
        vars->alpha += 0.0f;
        if (vars->alpha < 0.0f) {
            vars->alpha = 0.0f;
        }
        p->color = func_00476450(vars->red, vars->green, vars->blue, vars->alpha);
        p->angle--;
    }
}
