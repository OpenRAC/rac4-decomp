/* Not matching yet: SIZE ours 520 / disc 524 (tools/try_func.py func_L00_0061AFD0 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "vu0.h"

typedef struct {
    vu0_q velocity;
    s16 timer;
    s16 duration;
    u8 phase;
    u8 first;
    u8 second;
    u8 third;
    f32 size;
} Vars;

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
    Vars vars;
} Particle;

s32 D_0021EDC8 = 0;
s32 D_0021EDCC = 0;
s32 D_0021EDD0 = 0;
f32 D_0021EDD4 = 0;
s32 D_0021EDD8 = 0;
s32 D_0021EDDC = 0;
extern s32 func_00453508(s16 *);
extern s32 func_00453C68(s32, s32, f32);
extern s32 func_004756A8(s32, s32, f32);
extern f32 func_004756D0(f32, f32, f32);
extern void func_00490AC8(Particle *);

/* Three phases, each with its own length: moves on and spins at full speed, then slows down, grows and changes colour,
 * then stops, shrinks and fades. Frees itself after the third. Every other particle spins the other way. */
void func_L00_0061AFD0(Particle *p) {
    Vars *vars = &p->vars;

    if (func_00453508(&p->vars.timer)) {
        s32 phase = (s32)++vars->phase + 1;
        s32 duration;

        if (phase == 0) {
            duration = vars->first;
        } else if (phase == 1) {
            duration = vars->second;
        } else {
            duration = vars->third;
        }
        vars->timer = duration;
        vars->duration = duration;
    }
    if (vars->phase == 0) {
        s32 spin;
        s32 result;

        p->position = vu0_add_xyz(p->position, vars->velocity);
        spin = p->angle;
        if (!(((s32)p >> 8) & 1)) {
            result = spin - D_0021EDD8;
        } else {
            result = spin + D_0021EDD8;
        }
        p->angle = result;
    } else if (vars->phase == 1) {
        vu0_q step[1];
        f32 t;
        s32 turn;
        s32 spin;

        t = (f32)vars->timer;
        t /= (f32)vars->duration;
        step[0] = vars->velocity;
        step[0] = vu0_scale_f(step[0], t);
        turn = func_004756A8(D_0021EDDC, D_0021EDD8, t);
        p->position = vu0_add_xyz(p->position, step[0]);
        spin = p->angle + turn;
        if (!(((s32)p >> 8) & 1)) {
            spin = p->angle - turn;
        }
        p->angle = spin;
        p->size = func_004756D0(vars->size, D_0021EDD4, t);
        p->color = func_00453C68(D_0021EDCC, D_0021EDC8, t);
    } else if (vars->phase == 2) {
        f32 t;
        s32 turn;
        s32 spin;

        t = (f32)vars->timer;
        t /= (f32)vars->duration;
        turn = func_004756A8(0, D_0021EDDC, t);
        spin = p->angle + turn;
        if (!(((s32)p >> 8) & 1)) {
            spin = p->angle - turn;
        }
        p->angle = spin;
        p->size = func_004756D0(vars->size * 0.5f, vars->size, t);
        p->color = func_00453C68(D_0021EDD0, D_0021EDCC, t);
    } else {
        func_00490AC8(p);
    }
}
