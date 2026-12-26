/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    vu0_q rows[3];
} Axes;

typedef struct {
    vu0_q q;
} Point;

typedef struct {
    u8 pad00[0x24];
    f32 scale;
} Class;

typedef struct {
    vu0_q speed;
    f32 f10;
    s16 f14;
    u8 player_index;
    u8 weapon_level;
    f32 side_scale;
    f32 up_scale;
    u8 pad20[2];
    u8 f22;
    u8 pad23;
    s32 f24;
    s32 f28;
    u8 pad2C[4];
    s16 f30;
    u8 f32;
    u8 color_index;
    u8 pad34[0x3C - 0x34];
    f32 f3C;
    u8 pad40[0x50 - 0x40];
    vu0_q target;
    vu0_q up;
    s32 f70;
    s32 f74;
    s32 f78;
    s32 f7C;
} ThrownShieldVars;

typedef struct {
    u8 pad00[0x10];
    vu0_q pos;
    u8 pad20[3];
    u8 alpha;
    Class *class_data;
    u8 pad28[0x30 - 0x28];
    u8 f30;
    u8 f31;
    s16 f32;
    u16 mode_flags;
    u8 pad36[0x60 - 0x36];
    s32 tint_color;
    u8 pad64[0x70 - 0x64];
    f32 scale;
    u8 pad74[0x98 - 0x74];
    s32 collision;
    u8 pad9C[0xAC - 0x9C];
    ThrownShieldVars *vars;
    u8 padB0[0xB8 - 0xB0];
    void *parent;
    u8 padBC[2];
    u8 fBE;
    u8 padBF;
    Axes basis;
} Moby;

typedef struct {
    u8 pad00[0x20];
    vu0_q basis[3];
    u8 pad50[0x2F8 - 0x50];
    s16 f2F8;
    u8 pad2FA[0x26E4 - 0x2FA];
    void *inventory;
    u8 pad26E8[0x2EF0 - 0x26E8];
    Moby *moby;
    u8 pad2EF4[0x2F10 - 0x2EF4];
    u8 f2F10;
    u8 pad2F11[3];
    s32 team;
} Hero;

typedef struct {
    void (*f00)(s32);
} Hook;

/* The kind of game that is played. */
extern struct { s32 n; } multiplayer_match_mode;
extern vu0_q collision_hit_point;
extern const s32 thrown_shield_colors[];

extern s32 coll_test_line(vu0_q *, vu0_q *, s32, s32, s32);
extern Moby *moby_spawn(s32, s32);
extern Hook *class_vtable_get(s32, s32, s32);
extern f32 rand_range_signed(f32, f32);
extern f32 rand_angle(void);
extern void moby_set_state(Moby *, s32, s32);
extern void up_vector_on_magnetic_surface(Hero *, vu0_q *, vu0_q *);
extern s32 weapon_get_level(void *, s32);
extern s32 thrown_shield_get_color_index(Hero *);

/* The distance between two points. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q d = vu0_sub_xyz(a, b);

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(d, d), vu0_ones()), saved));
}

/* v with length 1. */
static __inline__ vu0_q unit(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* Gives the second axis of a matrix a length. */
static __inline__ void resize_side(Axes *axes, f32 length) {
    axes->rows[1] = vu0_resize_copy(axes->rows[1], length);
}

/* Gives the third axis of a matrix a length. */
static __inline__ void resize_up(Axes *axes, f32 length) {
    axes->rows[2] = vu0_resize_copy(axes->rows[2], length);
}

/* Throws a shot of a player from one point to another; 0 when no object is free. */
Moby *thrown_shield_spawn(s32 unused, Hero *hero, vu0_q from, vu0_q to, s32 started) {
    Point start, end;
    Moby *moby = moby_spawn(0x10A9, 0x80);
    ThrownShieldVars *vars;
    u32 axes;
    Hook *hook;
    f32 height, step_length;
    s32 color_index;

    if (moby == 0) {
        return 0;
    }
    vars = moby->vars;
    moby->f30 = moby->f32 = 0xFF;
    if (started) {
        moby_set_state(moby, 1, -1);
    } else {
        moby_set_state(moby, 0, -1);
    }
    moby->parent = hero->moby;
    vars->side_scale = 0.2f;
    vars->up_scale = 0.01f;
    moby->basis = hero->moby->basis;
    resize_side(&moby->basis, vars->side_scale);
    resize_up(&moby->basis, vars->up_scale);
    color_index = thrown_shield_get_color_index(hero);
    axes = (u32)hero->basis;
    vars->color_index = color_index;
    vars->player_index = hero->f2F10;
    vars->weapon_level = weapon_get_level(hero->inventory, 8);
    moby->pos = from;
    moby->tint_color = thrown_shield_colors[color_index];
    start.q = vu0_add_xyz(to, ((const vu0_q *)axes)[2]);
    end.q = vu0_sub_xyz(to, vu0_scale_xyz(((const vu0_q *)axes)[2], vu0_const_x(0x40400000)));
    height = 1.6f;
    if (multiplayer_match_mode.n == 1) {
        height = 1.2f;
    }
    hook = class_vtable_get(0x260A, 0, 4);
    if (hook != 0) {
        hook->f00(0);
    }
    if (coll_test_line(&start.q, &end.q, 0x82, 0, 0)) {
        vars->target = vu0_add_xyz(collision_hit_point, vu0_scale_xyz(((const vu0_q *)axes)[2], vu0_float_x(height)));
    } else {
        vars->target = to;
    }
    if (hook != 0) {
        hook->f00(1);
    }
    step_length = distance(to, from) / 20.0f;
    vars->speed = vu0_scale_xyz(unit(vu0_sub_xyz(to, from)), vu0_float_x(step_length));
    vars->f10 = rand_angle();
    vars->f24 = -1;
    vars->f30 = 40;
    vars->f14 = 0;
    vars->f28 = 0;
    moby->scale = moby->class_data->scale * 3.25f;
    moby->alpha = 50;
    moby->mode_flags |= 0x904;
    moby->collision = 0;
    vars->f70 = 0;
    vars->f74 = 0;
    vars->f78 = 0;
    vars->f7C = 0;
    vars->f3C = rand_range_signed(-0.049999997f, -0.03f);
    vars->f32 = 0;
    vars->f22 = hero != 0 && hero->f2F8 != 0;
    up_vector_on_magnetic_surface(hero, &moby->pos, &vars->up);
    vars->up = vu0_resize_copy(vars->up, 0.0033333334f);
    if (multiplayer_match_mode.n == 1) {
        if (hero->team == 0) {
            moby->fBE = (moby->fBE | 0x10) & 0xF7;
        } else if (hero->team == 1) {
            moby->fBE = (moby->fBE | 8) & 0xEF;
        } else {
            moby->fBE &= 0xE7;
        }
    }
    return moby;
}
