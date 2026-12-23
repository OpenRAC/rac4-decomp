/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    s32 f0;
    s32 fading;
    u8 spin;
    f32 growth;
    f32 rise;
    u32 color;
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

extern s32 func_00453508(s16 *);
extern void func_00490AC8(Particle *);

/* Spins, rises and grows; fades in over ten steps and then out over thirty, and frees itself. */
void func_L00_0060B208(Particle *p) {
    Vars *vars = &p->vars;

    p->angle += vars->spin;
    p->position = vu0_add_z(p->position, vu0_load_x(vars->rise));
    p->size *= vars->growth;
    if (vars->fading == 0) {
        if (func_00453508(&p->life)) {
            vars->fading = 1;
            p->life = 30;
            p->color = vars->color | 0x7F000000;
        } else {
            p->color = (((s32)((10 - p->life) * 9.6f) + 32) << 24) | vars->color;
        }
    } else {
        if (func_00453508(&p->life)) {
            func_00490AC8(p);
            return;
        }
        p->color = ((s32)(p->life * 4.2333333f) << 24) | vars->color;
    }
}
