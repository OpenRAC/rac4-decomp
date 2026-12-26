/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_05.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Moby Moby;
typedef struct Hero Hero;

typedef struct {
    u8 pad0[0x4C];
    s32 (*player_index)(Hero *);
} HeroMethods;

typedef struct {
    u8 pad0[0x100];
    f32 f100;
    f32 f104;
    f32 f108;
    f32 f10C;
    u8 pad110[0x90];
    s32 buttons;
} PadState;

struct Hero {
    u8 pad0[0x14];
    HeroMethods *methods;
    u8 pad18[0x3BA - 0x18];
    s16 input_lock_timer;
    u8 pad3BC[0x266D - 0x3BC];
    u8 is_local;
    u8 pad266E[0x2EFC - 0x266E];
    vu0_q *camera;
    PadState *pad;
};

typedef struct {
    u8 pad0[0x2B8];
    Hero *driver;
    u8 pad2BC[0x2DF - 0x2BC];
    u8 missile_slot;
} Vehicle;

typedef struct {
    u8 pad0[0x170];
    Vehicle *vehicle;
    f32 pitch;
    f32 aim_fraction;
    u8 pad17C[0x1F0 - 0x17C];
    u8 f1F0;
    u8 pad1F1[3];
    u8 shots_left;
    u8 reload_timer;
    u8 pad1F6[2];
    u8 f1F8;
    u8 f1F9;
    u8 alt_fire_held;
    u8 pad1FB[0x266 - 0x1FB];
    u8 f266;
    u8 f267;
    u8 f268;
} HoverShipGunPvars;

typedef struct {
    u8 pad0[0x10];
    s32 collision;
} MobyClass;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[4];
    MobyClass *class_data;
    u8 pad28[0x98 - 0x28];
    s32 collision;
    u8 pad9C[0xAC - 0x9C];
    HoverShipGunPvars *vars;
    u8 padB0[0x48];
    f32 yaw;
};

extern s32 D_00223220[2];
extern vu0_q coll_hit_point;
extern s32 is_multiplayer;
extern s32 local_play_mode;
extern u8 *match_rules;
extern vu0_q vector_from_angles_pal(void *, f32, f32, f32);
extern Moby *weapon_target_get(Hero *, vu0_q *, vu0_q *, s32, s32, f32, f32, f32, f32, f32);
extern void moby_get_aim_point(void *, void *, s32);
extern void target_marker_add(s32, Moby *, s32, vu0_q *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern f32 lerp_float_pal(f32, f32, f32);
extern s32 timer_tick_byte(u8 *);
extern void hover_ship_fire_gun(Moby *, vu0_q *, Moby *, u32);
extern void vehicle_gun_prune_targets(Moby *, HoverShipGunPvars *, vu0_q);
extern s32 hover_ship_gun_find_target(Moby *, HoverShipGunPvars *, vu0_q, Hero *, s32, s32);
extern vu0_q lock_on_draw_marks(Moby *, HoverShipGunPvars *, Hero *, vu0_q, s32 *, s32, s32);
extern s32 lock_on_take_target(Moby *, HoverShipGunPvars *, vu0_q *);
extern s32 shot_net_note_fired(Hero *, s32, u8, s32, vu0_q *, s32);

static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q v = vu0_sub_xyz(a, b);

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

/* Runs the guns of a vehicle's driver: draws a mark on the target in front and one on the point aimed at, reloads, and
 * fires the main gun and, in one mode of the game, the second weapon at its marked targets. */
void hover_ship_update_guns(Moby *moby) {
    HoverShipGunPvars *vars = moby->vars;
    Vehicle *vehicle = vars->vehicle;
    Hero *hero = vehicle->driver;
    PadState *pad = NULL;
    vu0_q facing;
    vu0_q place;
    vu0_q way;
    vu0_q reach;
    Moby *target;
    f32 aim_fraction;
    f32 part;
    u32 color;
    s32 kind;

    if (hero->input_lock_timer == 0) {
        pad = hero->pad;
    }
    moby->collision = 0;
    facing = vector_from_angles_pal(D_00223220, 1.0f, moby->yaw, -vars->pitch);
    target = weapon_target_get(hero, &moby->position, &facing, 0, 0, 0.04363323f, 0.08726646f, 70.0f, 0.6981317f, 0.2617994f);
    if (target != NULL) {
        moby_get_aim_point(target, &place, 0);
        color = 0xFF0F0FFF;
        kind = 0x26;
        part = distance(hero->camera[0], place) / 150.0f;
        target_marker_add(hero->methods->player_index(hero), moby, color, &place, kind, -1, 4, fabs_asm(1.0f - part * 0.6f), 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
    }
    reach = vu0_const_x(0x42200000);
    way = vu0_scale_xyz(facing, reach);
    place = vu0_add_xyz(moby->position, way);
    if (coll_test_line(&moby->position, &place, 0, moby, 0)) {
        aim_fraction = distance(moby->position, coll_hit_point) / 40.0f;
    } else {
        aim_fraction = 1.0f;
    }
    if (aim_fraction < vars->aim_fraction) {
        vars->aim_fraction = lerp_float_pal(vars->aim_fraction, aim_fraction, 0.23861672f);
    } else {
        vars->aim_fraction = lerp_float_pal(vars->aim_fraction, aim_fraction, 0.034792762f);
    }
    place = vu0_add_xyz(moby->position, vu0_scale_xyz(way, vu0_load_x(vars->aim_fraction)));
    color = 0xFF0FFF0F;
    kind = 0x26;
    part = distance(hero->camera[0], place) / 150.0f;
    target_marker_add(hero->methods->player_index(hero), moby, color, &place, kind, -1, 4, fabs_asm(0.9f - part * 0.65f), 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
    if (timer_tick_byte(&vars->reload_timer) && vars->shots_left < 8) {
        vars->reload_timer = 25;
        vars->shots_left++;
    }
    if (vars->shots_left != 0) {
        s32 count = vars->f1F8 + 1;

        if (count > 10) {
            count = 10;
        }
        vars->f1F8 = count;
    } else {
        vars->f1F8 = 0;
    }
    if (pad != NULL && (pad->buttons & 0x28) && vars->f1F0 == 0 && vars->shots_left != 0 && vars->f1F8 >= 3) {
        if (is_multiplayer == 1 && match_rules != 0 && match_rules[0x20] == 0) {
            vars->shots_left--;
        }
        vars->reload_timer = 25;
        hover_ship_fire_gun(moby, &place, target, 0xFFFFFFFF);
    }
    if (is_multiplayer == 0 && local_play_mode == 0) {
        s32 fire = 0;
        s32 found;

        vehicle_gun_prune_targets(moby, vars, facing);
        if (hero->input_lock_timer == 0) {
            if (pad->buttons & 4) {
                fire = 1;
            }
        } else {
            vars->alt_fire_held = 0;
        }
        found = hover_ship_gun_find_target(moby, vars, facing, hero, fire, 1);
        lock_on_draw_marks(moby, vars, hero, facing, NULL, found, 1);
        timer_tick_byte(&vars->f268);
        if (!fire && vars->f268 == 0) {
            s32 other = lock_on_take_target(moby, vars, &place);

            if (other != 0 || (vars->alt_fire_held != 0 && vars->f266 == 0)) {
                shot_net_note_fired(hero, 10, vehicle->missile_slot, other, &place, 0);
                vehicle->missile_slot = (vehicle->missile_slot + 1) % 6;
                vars->f268 = 7;
                vars->f266 = 12;
                vars->f267 = 12;
            }
        }
        vars->alt_fire_held = fire;
    }
    moby->collision = moby->class_data->collision;
}
