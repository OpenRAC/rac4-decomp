/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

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
    u8 type;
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

Setting three_phase_second_color = {0x70802010};
Setting three_phase_first_color = {0x40206080};
Setting three_phase_end_color = {0x101080};
f32 three_phase_grown_size = 52500.0f;
Setting three_phase_full_spin_step = {0x10};
Setting three_phase_slow_spin_step = {4};
extern s32 timer_tick_short(s16 *);
extern s32 color_mix(s32, s32, f32);
extern s32 lerp_int(s32, s32, f32);
extern f32 lerp_float(f32, f32, f32);
extern void particle_free(Particle *);

/* Three phases, each with its own length: moves on and spins at full speed, then slows down, grows and changes colour,
 * then stops, shrinks and fades. Frees itself after the third. Every other particle spins the other way. */
void particle_update_three_speed_phases(Particle *p) {
    Vars *vars = &p->vars;

    if (timer_tick_short(&p->vars.timer)) {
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
            result = spin - three_phase_full_spin_step.value;
        } else {
            result = spin + three_phase_full_spin_step.value;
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
        turn = lerp_int(three_phase_slow_spin_step.value, three_phase_full_spin_step.value, t);
        p->position = vu0_add_xyz(p->position, step);
        spin = p->angle + turn;
        if (!(((s32)p >> 8) & 1)) {
            spin = p->angle - turn;
        }
        p->angle = spin;
        p->size = lerp_float(vars->size, three_phase_grown_size, t);
        p->color = color_mix(three_phase_first_color.value, three_phase_second_color.value, t);
    } else if (vars->phase == 2) {
        f32 t;
        s32 turn;
        s32 spin;

        t = (f32)vars->timer / (f32)vars->duration;
        turn = lerp_int(0, three_phase_slow_spin_step.value, t);
        spin = p->angle + turn;
        if (!(((s32)p >> 8) & 1)) {
            spin = p->angle - turn;
        }
        p->angle = spin;
        p->size = lerp_float(vars->size * 0.5f, vars->size, t);
        p->color = color_mix(three_phase_end_color.value, three_phase_first_color.value, t);
    } else {
        particle_free(p);
    }
}
