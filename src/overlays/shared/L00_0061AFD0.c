/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    s32 value;
} Setting;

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

Setting D_0021EDC8 = {0x70802010};
Setting D_0021EDCC = {0x40206080};
Setting D_0021EDD0 = {0x101080};
f32 D_0021EDD4 = 52500.0f;
Setting D_0021EDD8 = {0x10};
Setting D_0021EDDC = {4};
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
            result = spin - D_0021EDD8.value;
        } else {
            result = spin + D_0021EDD8.value;
        }
        p->angle = result;
    } else if (vars->phase == 1) {
        vu0_q step;
        f32 t;
        s32 turn;
        s32 spin;

        t = (f32)vars->timer / (f32)vars->duration;
        step = vars->velocity;
        step = vu0_scale_xyz(step, vu0_float_x(t));
        turn = func_004756A8(D_0021EDDC.value, D_0021EDD8.value, t);
        p->position = vu0_add_xyz(p->position, step);
        spin = p->angle + turn;
        if (!(((s32)p >> 8) & 1)) {
            spin = p->angle - turn;
        }
        p->angle = spin;
        p->size = func_004756D0(vars->size, D_0021EDD4, t);
        p->color = func_00453C68(D_0021EDCC.value, D_0021EDC8.value, t);
    } else if (vars->phase == 2) {
        f32 t;
        s32 turn;
        s32 spin;

        t = (f32)vars->timer / (f32)vars->duration;
        turn = func_004756A8(0, D_0021EDDC.value, t);
        spin = p->angle + turn;
        if (!(((s32)p >> 8) & 1)) {
            spin = p->angle - turn;
        }
        p->angle = spin;
        p->size = func_004756D0(vars->size * 0.5f, vars->size, t);
        p->color = func_00453C68(D_0021EDD0.value, D_0021EDCC.value, t);
    } else {
        func_00490AC8(p);
    }
}
