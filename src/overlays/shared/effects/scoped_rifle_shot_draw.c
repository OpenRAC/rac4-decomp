/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Player Player;

typedef struct {
    u8 pad0[0x4C];
    s32 (*f4C)(Player *);
} Methods;

struct Player {
    u8 pad0[0x14];
    Methods *methods;
    u8 pad18[0x25B4];
    s32 state;
    u8 pad25D0[0x9D];
    u8 is_local;
};

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    vu0_q f20;
    u8 pad30[0x11];
    u8 power;
    u8 pad42[0xA];
    f32 f4C;
    f32 f50;
    f32 f54;
    u8 pad58[8];
    f32 fade;
    Player *owner;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    Vars *pvars;
} Moby;

extern s32 current_view;
extern void scoped_rifle_shot_draw_line(Moby *, vu0_q, f32);
extern void scoped_rifle_shot_draw_core(Moby *, vu0_q, vu0_q, f32, f32, f32);
extern void scoped_rifle_shot_draw_light_bands(Moby *moby, vu0_q center, f32 width, f32 height, f32 time, f32 angle, f32 width_end, f32 height_end, s32 kind, s32 mode, s32 color, s32 color_end, s32 sides);
extern void scoped_rifle_shot_draw_upgraded(Moby *, vu0_q, f32);
extern void scoped_rifle_shot_draw_rings(Moby *);

/* The view number of a player, from its method at +0x4C. */
static __inline__ s32 id_of(Player *player) {
    return player->methods->f4C(player);
}

static __inline__ f32 least(f32 a, f32 b) {
    return b < a ? b : a;
}

/* How far the end stands off: nothing for an owner in state 0x1D. */
static __inline__ f32 step_of(Player *owner) {
    f32 step = 0.02f;
    if (owner != 0 && owner->state == 0x1D) {
        step = 0.0f;
    }
    return step;
}

/* The length of a vector. */
static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xyz(vu0_square(v), vu0_ones()), saved));
}

/* Draws the beam between an object and its owner: a glow at the start, the line and two rings, or the short form. */
void scoped_rifle_shot_draw(Moby *moby) {
    Vars *vars = moby->pvars;
    vu0_q way, end, from;
    f32 size, step;

    if (vars->owner != 0 && vars->owner->is_local != 0 && id_of(vars->owner) == current_view) {
        from = vars->f10;
        way = vu0_sub_xyz(moby->position, from);
    } else {
        from = vars->f20;
        way = vu0_sub_xyz(moby->position, from);
    }
    step = step_of(vars->owner);
    if (vars->owner != 0 && vars->owner->is_local != 0 && id_of(vars->owner) == current_view) {
        end = vu0_add_xyz(vu0_scale_xyz(way, vu0_float_x(step)), vars->f10);
    } else {
        end = vu0_add_xyz(vu0_scale_xyz(way, vu0_float_x(step)), vars->f20);
    }
    size = length(way);
    if (vars->power == 0) {
        scoped_rifle_shot_draw_line(moby, end, 0.25f);
        scoped_rifle_shot_draw_core(moby, end, moby->position, vars->fade, vars->f4C, size);
        size = least(size, 30.0f);
        scoped_rifle_shot_draw_light_bands(moby, end, size, 0.4f, vars->fade, vars->f54, 4.0f, 1.0f, 0x43, 2, 0x70ED, 0x2752, 8);
        scoped_rifle_shot_draw_light_bands(moby, end, size, 0.8f, vars->fade, vars->f50, 2.0f, 0.2f, 0x53, 0, 0x4EFF, 0x38ED, 0x10);
    } else {
        scoped_rifle_shot_draw_upgraded(moby, end, 0.25f);
        scoped_rifle_shot_draw_rings(moby);
    }
}
