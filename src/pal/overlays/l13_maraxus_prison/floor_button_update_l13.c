/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 r, g, b;
} Color;

typedef struct {
    u8 pad0[0x64];
    s32 target_color;
    f32 color_blend;
    Color pressed_color;
    Color idle_color;
    u8 pressed;
    u8 stays_down;
    s32 timer;
    s32 alternate;
    u8 pad7C[0x90 - 0x7C];
    vu0_q rest;
} Vars;

typedef struct {
    u8 pad0[0x24];
    f32 scale;
} Class;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[3];
    Class *class_info;
    u8 pad28[0x34 - 0x28];
    u16 flags;
    u8 pad36[0x60 - 0x36];
    s32 color;
    u8 pad64[0x6A - 0x64];
    u16 frames;
    u8 pad6C[4];
    f32 scale;
    u8 pad74[0xAC - 0x74];
    Vars *vars;
    u8 padB0[0xBE - 0xB0];
    u8 state_flags;
} Moby;

extern vu0_q D_00239860[];
extern s32 zone_point_is_in_current_zone(vu0_q);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, Moby *, s32);
extern void moby_set_interact_record(void *, s32, s32, s32, s32);
extern void func_00474368(Moby *, s32, s32);
extern s32 floor_button_is_pressed_l13(Moby *);
extern s32 sound_play_moby_pal(s32, s32, Moby *);
extern s32 color_mix_pal(s32, s32, f32);
extern s32 timer_tick_pal(s32 *);
extern f32 math_sin(f32);
extern s32 color_modulate(s32, s32);

/* A colour as one word, opaque. */
static __inline__ s32 packed(s32 r, s32 g, s32 b) {
    return (0x80 << 24) | (b << 16) | (g << 8) | r;
}

/* The lower and the higher of two numbers. */
static __inline__ f32 low(f32 a, f32 b) {
    return b < a ? b : a;
}

static __inline__ f32 high(f32 a, f32 b) {
    return a < b ? b : a;
}

/* How much of the 12.8 frames of a move has passed. */
static __inline__ f32 ratio(s32 frames) {
    f32 length = 12.833333f; return frames / length;
}

/* A height in the moby's own size. */
static __inline__ f32 sized(Moby *moby, f32 height) {
    f32 size = moby->scale * height;
    return size / moby->class_info->scale;
}

/* Whether this is the first update in the moby's present state; marks the state as seen. */
static __inline__ s32 is_new_state(Moby *moby) {
    s32 first = !(moby->state_flags & 1);
    if (first) {
        moby->state_flags |= 1;
        return 1;
    }
    return 0;
}

/* Update of a floor button: it rests until something stands on it, sinks, stays down while pressed or for good, and rises
 * again. Its colour pulses between the idle and the pressed one. */
void floor_button_update_l13(Moby *moby) {
    Vars *vars;
    vu0_q probe[2];
    s32 color;
    f32 pulse, period;

    if (!zone_point_is_in_current_zone(moby->position)) {
        return;
    }
    vars = moby->vars;
    switch (moby->state) {
    case 0:
        probe[1] = probe[0] = moby->position;
        probe[0] = vu0_sub_z(probe[0], vu0_const_x(0x3F800000));
        probe[1] = vu0_add_z(probe[1], vu0_const_x(0x3F800000));
        if (coll_test_line(&probe[1], &probe[0], 2, moby, 0)) {
            moby->position = vu0_copy_z(moby->position, D_00239860[0]);
        }
        moby_set_interact_record(moby, 8, vars->alternate != 0, 1, 0);
        moby->position = vu0_add_z(moby->position, vu0_float_x(sized(moby, -0.36f)));
        vars->rest = moby->position;
        moby->flags |= 0x10;
        func_00474368(moby, 4, -1);
        break;
    case 1: {
        vu0_q target;
        f32 t, size;
        moby->state_flags |= 4;
        size = moby->scale * 0.04f;
        size = size / moby->class_info->scale;
        target = vu0_sub_z(vars->rest, vu0_float_x(size));
        t = low(ratio(moby->frames++), 1.0f);
        moby->position = vu0_add_xyz(vars->rest, vu0_scale_xyz(vu0_sub_xyz(target, vars->rest), vu0_float_x(t)));
        if (t >= 1.0f) {
            func_00474368(moby, 2, -1);
        }
        break;
    }
    case 3: {
        vu0_q target;
        f32 t;
        target = vu0_sub_z(vars->rest, vu0_float_x(sized(moby, 0.04f)));
        t = 1.0f - low(ratio(moby->frames++), 1.0f);
        moby->position = vu0_add_xyz(vars->rest, vu0_scale_xyz(vu0_sub_xyz(target, vars->rest), vu0_float_x(t)));
        if (t <= 0.0f) {
            func_00474368(moby, 4, -1);
        }
        break;
    }
    case 4:
        if (is_new_state(moby)) {
            vars->target_color = packed(vars->idle_color.r, vars->idle_color.g, vars->idle_color.b);
            vars->pressed = 0;
            moby->position = vars->rest;
            moby->state_flags &= ~4;
        }
        if (floor_button_is_pressed_l13(moby)) {
            func_00474368(moby, 1, -1);
        }
        break;
    case 2:
        if (is_new_state(moby)) {
            moby->position = vars->rest;
            moby->position = vu0_sub_z(moby->position, vu0_float_x(sized(moby, 0.04f)));
            vars->pressed = 1;
            vars->target_color = packed(vars->pressed_color.r, vars->pressed_color.g, vars->pressed_color.b);
            sound_play_moby_pal(0, 0, moby);
            moby->state_flags |= 4;
        }
        if (!vars->stays_down && !floor_button_is_pressed_l13(moby)) {
            func_00474368(moby, 3, -1);
        }
        break;
    }
    if (vars->target_color == packed(vars->pressed_color.r, vars->pressed_color.g, vars->pressed_color.b)) {
        vars->color_blend = low(vars->color_blend + 0.03f, 1.0f);
    } else {
        vars->color_blend = high(vars->color_blend - 0.03f, 0.0f);
    }
    color = color_mix_pal(packed(vars->idle_color.r, vars->idle_color.g, vars->idle_color.b),
                          packed(vars->pressed_color.r, vars->pressed_color.g, vars->pressed_color.b), vars->color_blend);
    if (timer_tick_pal(&vars->timer)) {
        vars->timer = 50;
    }
    period = 50.0f; pulse = math_sin(vars->timer * 6.2831855f / period) * 0.5f + 0.5f;
    {
        s32 low = color_modulate(color, 0x80B0B0B0);
        moby->color = color_mix_pal(low, color_modulate(color, 0x80505050), pulse);
    }
}
