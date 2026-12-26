/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_41.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 p0[0x24];
    f32 scale;
} Shape;

typedef struct Moby Moby;

typedef struct {
    s32 item;
    Moby *model;
    s32 unused08;
    s32 delay;
    s32 taken_time;
    s32 taker_id;
    u8 p18[0x20 - 0x18];
    Moby *extra;
    f32 up[3];
    s32 f30[4];
    f32 scale;
} Vars;

struct Moby {
    u8 p0[0x10];
    vu0_q pos;
    u8 state;
    u8 p21[3];
    Shape *shape;
    u8 p28[0x31 - 0x28];
    u8 f31;
    u8 p32[2];
    u16 flags;
    u8 p36[0x6A - 0x36];
    u16 state_frames;
    u8 p6C[0x70 - 0x6C];
    f32 scale;
    u8 p74[0x98 - 0x74];
    s32 collision;
    u8 p9C[0xAC - 0x9C];
    Vars *vars;
    u8 pB0[0xBC - 0xB0];
    s16 class;
    u8 marks;
};

typedef struct {
    s32 id;
    u8 p4[0xA0 - 4];
    vu0_q pos;
    u8 pB0[0x266D - 0xB0];
    u8 active;
} Player;

typedef struct {
    vu0_q pos;
    vu0_q f10;
    vu0_q normal;
} Contact;

extern s32 level_game_time[];
extern s32 *hero_count_ptr;
extern s32 current_level;
extern s32 draw_callbacks;
extern Contact coll_hit_point;
extern s32 coll_sphere_push(vu0_q *, f32, s32, void *);
extern s32 collision_hit_material(void);
extern void callback_list_append_pal(void *, void (*)(void), void *);
extern void func_00474368(Moby *, s32, s32);
extern f32 collision_ground_height(vu0_q, s32, s32, f32, f32);
extern f32 math_approach(f32 *, f32, f32);
extern void sound_stop_moby_voices(Moby *, s32);
extern Player *local_hero_get_pal(s32);
extern Player *hero_find_by_uid(u32);
extern s32 match_rules_allow_item(s32);
extern void autoaim_table_add_moby(Moby *, s32);
extern s32 moby_make_guber(Moby *, s32, s32);
extern s32 item_stand_get_weapon_id_pal(s32);
extern s32 item_stand_can_hero_take(Player *, Moby *);
extern void item_stand_spawn_model(Moby *);
extern void item_stand_spin_model(Moby *);
extern void item_stand_rings_draw(void);
extern void item_stand_remove_model(Moby *);
extern s32 item_stand_give_to_player(Moby *, Player *);
extern void item_stand_glow_draw(Moby *);
extern void item_stand_release_effects(Moby *);

/* Writes the x, y and z of a vector. */
static __inline__ void unpack(f32 *out, const vu0_q *v) {
    vec_unpack(out, *v);
}

/* True the first time it is asked in a state. */
static __inline__ s32 entered(Moby *moby) {
    if ((moby->marks ^ 1) & 1) {
        moby->marks |= 1;
        return 1;
    }
    return 0;
}

/* True when a is below b. */
static __inline__ s64 below(f32 a, f32 b) {
    s64 r = 1;

    if (!(a < b)) {
        r = 0;
    }
    return r;
}

/* The squared distance between two points. */
static __inline__ f32 distance_squared(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q v = vu0_sub_xyz(a, b);

    v = vu0_sum_lo_xyz(vu0_square(v), vu0_ones());
    saved[0] = v;
    return vu0_read_x(v);
}

/* Update of an item stand. State 0 sets it on the ground and spawns the item's model, 1 waits
   for a player within 2 units, 2 hands the item over after 75 frames, and 3 draws the pickup
   rings while the item is away. */
void item_stand_update(Moby *moby) {
    Vars *vars = moby->vars;
    s32 i, k, weapon_id, found;
    f32 ground_height;
    Player *player, *taker;
    f32 *up;

    moby->collision = 0;
    moby->flags = (moby->flags | 0x41) & 0xEFFF;
    sound_stop_moby_voices(moby, 1);
    if ((moby->flags & 0x80) && current_level == 4) {
        return;
    }
    switch (moby->state) {
    case 0:
        if (entered(moby)) {
            weapon_id = item_stand_get_weapon_id_pal(vars->item);
            if (weapon_id != 0) {
                match_rules_allow_item(weapon_id);
            }
            moby_make_guber(moby, -1, 1);
            found = 0;
            up = vars->up;
            vars->delay *= 1000;
            *(vu0_q *)up = 0;
            if (coll_sphere_push(&moby->pos, 2.0f, 0x1026, moby) && collision_hit_material() == 2) {
                found = 1;
                unpack(up, &coll_hit_point.normal);
                moby->pos = coll_hit_point.pos;
            }
            if (!found) {
                ground_height = collision_ground_height(moby->pos, 0, 0, 1.0f, 32.0f);
                if (below(vec_z(moby->pos), ground_height) & 0xFF) {
                    moby->pos = vu0_set_z(moby->pos, vu0_float_x(ground_height));
                }
            }
        }
        item_stand_spawn_model(moby);
        autoaim_table_add_moby(moby, -1);
        moby->marks &= 0xE7;
        for (k = 3; k >= 0; k--) {
            vars->f30[k] = 0;
        }
        vars->scale = 1.0f;
        break;
    case 1:
        item_stand_spin_model(moby);
        item_stand_glow_draw(moby);
        for (i = 0; i < hero_count_ptr[0]; i++) {
            player = local_hero_get_pal(i);
            if (player != 0 && distance_squared(player->pos, moby->pos) < 4.0f && item_stand_can_hero_take(player, moby)) {
                if (vars->model != 0) {
                    vars->model->flags |= 0x41;
                    vars->model->flags &= 0xEFFF;
                    vars->model->collision = 0;
                    sound_stop_moby_voices(vars->model, 1);
                    if (vars->model->class == 0x2106) {
                        vars->extra->flags |= 0x41;
                        vars->extra->flags &= 0xEFFF;
                        vars->extra->collision = 0;
                        sound_stop_moby_voices(vars->extra, 1);
                    }
                }
                vars->taker_id = player->id;
                func_00474368(moby, 2, -1);
                break;
            }
        }
        break;
    case 2:
        moby->state_frames++;
        if (vars->model != 0 && vars->model->f31 != 0) {
            item_stand_glow_draw(moby);
        }
        if (moby->state_frames > 75) {
            taker = hero_find_by_uid(vars->taker_id);
            if (taker != 0 && taker->active != 0 && item_stand_give_to_player(moby, taker)) {
                item_stand_remove_model(moby);
                item_stand_release_effects(moby);
                vars->taken_time = level_game_time[0];
                func_00474368(moby, 3, -1);
            } else {
                func_00474368(moby, 1, -1);
            }
        }
        break;
    case 3:
        if (vars->model != 0 && vars->model->f31 != 0) {
            item_stand_glow_draw(moby);
        }
        callback_list_append_pal(&draw_callbacks, item_stand_rings_draw, moby);
        break;
    }
    if (vars->model != 0 && vars->model->f31 == 0) {
        item_stand_release_effects(moby);
    }
    math_approach(&vars->scale, 1.0f, 0.120000005f);
    if (vars->model != 0) {
        vars->model->scale = vars->model->shape->scale * 2.0f * vars->scale;
        if (vars->model->class == 0x2106 && vars->extra != 0) {
            vars->extra->scale = vars->extra->shape->scale * (vars->scale * 2.0f * 1.375f);
        }
    }
}
