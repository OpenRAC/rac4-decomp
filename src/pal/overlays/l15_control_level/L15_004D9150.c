/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_15.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Vars Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x2C - 0x21];
    u8 slot;
    u8 pad2D[0x69 - 0x2D];
    u8 stage;
    u8 pad6A[0xAC - 0x6A];
    Vars *vars;
    u8 padB0[0xBC - 0xB0];
    s16 class;
    u8 padBE[2];
    vu0_q basis[3];
} Moby;

struct Vars {
    u8 pad00[0x50];
    f32 health;
    s32 full;
    u8 pad58[0x104 - 0x58];
    Moby *parts[3];
    u8 pad110[0x1D0 - 0x110];
    s32 flashed;
    s32 group;
    s32 pair[2];
    s32 side;
    s32 order;
    s32 wave;
    s32 timer;
};

typedef struct {
    u8 pad00[0x20];
    Moby *from;
    u8 pad24[8];
    f32 damage;
} Hit;

typedef struct {
    u8 pad00[0x3C];
    Moby *moby;
} HitSlot;

typedef struct {
    u8 pad0000[0x2E20];
    f32 health;
} Hero;

typedef struct {
    u8 pad000[0x144];
    Moby *target;
    s32 f148;
    u8 pad14C[0x470 - 0x14C];
} View;

extern s32 *hero_count_ptr;
extern s32 game_frame_count;
extern s32 is_multiplayer;
extern s32 local_play_mode;
extern u8 *moby_array;
extern s32 moby_group_max;
extern View view_cameras[];
extern HitSlot damage_queue[];
extern s16 *moby_group_lists[];
extern Hero *hero_list[10];
extern vu0_q beam_gun_first_arc_local_ends[];
extern vu0_q beam_gun_second_arc_local_ends[];
extern vu0_q beam_gun_first_arc_ends[];
extern vu0_q beam_gun_second_arc_ends[];
extern s32 beam_gun_second_arc_offsets[];
extern s32 beam_gun_first_arc_offsets[];
s32 control_boss_defeat_count = 0;
u8 control_boss_defeat_counted = 0;
Moby *control_boss_moby = 0;

extern s32 timer_tick_pal(s32 *);
extern s32 rand_below_pal(s32);
extern void moby_set_anim(Moby *, s32, s32, f32);
extern void func_00474368(Moby *, s32, s32);
extern Hit *moby_damage_get(Moby *, s32, s32);
extern void moby_set_tint(void *, s32, s32, s32);
extern void moby_update_tint(void *, s32);
extern void moby_resolve_hit_damage_pal(Moby *, f32 *, Hit *);
extern void sound_play_class_at(s32, s32, void *, void *, s32);
extern void frame_queue_push(void *);
extern void func_L00_006215A0__pal(void *, s32, s32);
extern void func_L00_006263E8__pal(f32);
extern void platform_set_mode(void *, s32, f32);
extern s16 func_L15_00499000(Moby *);
extern void control_boss_say_damaged(Moby *, f32);
extern void control_boss_say_players_down(Moby *);
extern void control_boss_init(Moby *);

/* Whether none of the players is alive. */
static __inline__ s32 all_dead(void) {
    s32 dead = 1;
    Hero *hero;
    s32 i;

    for (i = 0, hero = hero_list[0]; i < 10; hero = hero_list[++i]) {
        if (hero != 0 && hero->health > 0.0f) {
            dead = 0;
        }
    }
    return dead;
}

/* Joins two halves of a vector. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* Four words of a table as a vector. */
static __inline__ vu0_q load_row(const s32 *table, s32 i) {
    return join(vu0_load_pair(table[i], table[i + 1]), vu0_load_pair(table[i + 2], table[i + 3]));
}

/* The hit an object took, if any. */
static __inline__ Hit *hit_of(Moby *moby) {
    if (moby->slot == 0xFF || (&damage_queue[0] + moby->slot)->moby != moby) {
        return 0;
    } else {
        return moby_damage_get(moby, 0x0FFFFFFF, 0);
    }
}

/* Length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

/* Whether a list entry is past the end of its group: no group, or the first entry of the next group. */
#define END_OF(group, entry) \
    (((group) & 0xFF) == 0xFF || D_002227E0 < (group) || (entry) == 0 || \
     (*((entry) - 1) < 0 && (entry) != D_00288C20[group]))

/* The object of an entry. */
static __inline__ Moby *object_of(const s16 *entry) {
    return (Moby *)((u32)moby_array + ((*(u16 *)entry & 0x7FFF) << 8));
}

/* Sends the chosen helper off and starts the next wait, or ends the wave when there was none. */
static __inline__ void send(Vars *vars, Moby *chosen) {
    if (chosen != 0) {
        platform_set_mode(chosen, vars->order, 500.5f);
        vars->timer = 8;
    } else {
        vars->wave = 0;
    }
}

/* Updates the control level's large enemy: the hits it took, the views that aim at it and the orders to its helpers. */
void func_L15_004D9150(Moby *moby) {
    Vars *vars = moby->vars;
    s32 active;
    s32 k;
    s32 i;

    control_boss_moby = moby;
    if (all_dead()) {
        control_boss_say_players_down(moby);
    }
    func_L00_006215A0__pal(moby, 7, -1);
    if (moby->stage == 0) {
        control_boss_init(moby);
    }
    if (moby->stage == 3) {
        beam_gun_first_arc_local_ends[0] = load_row(beam_gun_first_arc_offsets, 0);
        beam_gun_first_arc_local_ends[1] = load_row(beam_gun_first_arc_offsets, 4);
        beam_gun_second_arc_local_ends[0] = load_row(beam_gun_second_arc_offsets, 0);
        beam_gun_second_arc_local_ends[1] = load_row(beam_gun_second_arc_offsets, 4);
        beam_gun_first_arc_ends[0] = vu0_turn(beam_gun_first_arc_local_ends[0], vars->parts[1]->basis);
        beam_gun_first_arc_ends[0] = vu0_add_apart_xyz(beam_gun_first_arc_ends[0], vars->parts[1]->position);
        beam_gun_first_arc_ends[1] = vu0_turn(beam_gun_first_arc_local_ends[1], vars->parts[1]->basis);
        beam_gun_first_arc_ends[1] = vu0_add_apart_xyz(beam_gun_first_arc_ends[1], vars->parts[1]->position);
        beam_gun_second_arc_ends[0] = vu0_turn(beam_gun_second_arc_local_ends[0], vars->parts[1]->basis);
        beam_gun_second_arc_ends[0] = vu0_add_apart_xyz(beam_gun_second_arc_ends[0], vars->parts[1]->position);
        beam_gun_second_arc_ends[1] = vu0_turn(beam_gun_second_arc_local_ends[1], vars->parts[1]->basis);
        beam_gun_second_arc_ends[1] = vu0_add_apart_xyz(beam_gun_second_arc_ends[1], vars->parts[1]->position);
    }
    active = moby->state != 12;
    if (hero_list[0]->health <= 0.0f) {
        s32 second;

        if (is_multiplayer == 0 && (second = local_play_mode) == 1 && hero_list[1]->health <= 0.0f) {
            active = 0;
        } else if (is_multiplayer != 0 || second != 1) {
            active = 0;
        }
    }
    if (active) {
        Hit *hit = hit_of(moby);
        Hit *other = 0;
        f32 damage;

        if (moby->stage == 3) {
            if (vars->parts[1]->slot != 0xFF && (&damage_queue[0] + vars->parts[1]->slot)->moby == vars->parts[1]) {
                other = moby_damage_get(vars->parts[1], 0x0FFFFFFF, 0);
            }
            if (other != 0 && (hit == 0 || hit->damage < other->damage)) {
                hit = other;
            }
            other = hit_of(vars->parts[2]);
            if (other != 0 && (hit == 0 || hit->damage < other->damage)) {
                hit = other;
            }
        }
        damage = 0.0f;
        moby_resolve_hit_damage_pal(moby, &damage, hit);
        if (hit != 0 && hit->from != 0 && hit->from->class == 0x20F0) {
            damage = 0.0f;
        }
        if (moby->stage == 2) {
            damage = 0.0f;
        }
        if (damage > 0.0f) {
            sound_play_class_at(2, 0, moby, 0, 0x260B);
            control_boss_say_damaged(moby, damage);
            moby_set_tint(moby, 1, 0, 0);
            if (moby->stage == 1) {
                vars->health -= damage;
            } else if (moby->stage == 3) {
                vars->health -= damage;
                if (vars->health <= 0.0f) {
                    func_00474368(moby, 0xC, 4);
                }
            }
            func_L00_006263E8__pal(vars->health / vars->full);
            if (vars->flashed == 0) {
                vars->flashed = 500;
                moby_set_anim(vars->parts[0], 2, 7, 0.0f);
            }
        }
    }
    moby->slot = 0xFF;
    vars->parts[1]->slot = 0xFF;
    vars->parts[2]->slot = 0xFF;
    for (k = 0; k < *hero_count_ptr; k++) {
        View *view = &view_cameras[k];

        if (view->target == 0) {
            view->target = moby;
            view->f148 = 0;
        }
    }
    moby_update_tint(moby, 0);
    if (game_frame_count % 250 == 0) {
        vars->side ^= 1;
        for (i = 0; i < 2; i++) {
            s16 *entry = moby_group_lists[vars->pair[i]];

            while (!END_OF(vars->pair[i], entry)) {
                Moby *object = object_of(entry);

                if (object == 0) {
                    break;
                }
                entry++;
                platform_set_mode(object, i != vars->side, 500.5f);
            }
        }
    }
    if (vars->wave != 0) {
        s16 *entry;
        Moby *object;

        if (vars->wave == 4) {
            entry = moby_group_lists[vars->group];

            while (!END_OF(vars->group, entry)) {
                object = object_of(entry);

                if (object == 0) {
                    break;
                }
                entry++;
                platform_set_mode(object, vars->order, 500.5f);
            }
            vars->wave = 0;
        } else if (vars->wave == 1) {
            if (timer_tick_pal(&vars->timer)) {
                Moby *best = 0;
                f32 shortest = 0.0f;

                entry = moby_group_lists[vars->group];

                while (!END_OF(vars->group, entry)) {
                    object = object_of(entry);

                    if (object == 0) {
                        break;
                    }
                    if (func_L15_00499000(object) != vars->order) {
                        f32 length = length_of(object->position);

                        if (best == 0 || length < shortest) {
                            best = object;
                            shortest = length;
                        }
                    }
                    entry++;
                }
                send(vars, best);
            }
        } else if (vars->wave == 2) {
            if (timer_tick_pal(&vars->timer)) {
                Moby *best = 0;
                f32 longest = 0.0f;
                entry = moby_group_lists[vars->group];

                while (!END_OF(vars->group, entry)) {
                    object = object_of(entry);

                    if (object == 0) {
                        break;
                    }
                    if (func_L15_00499000(object) != vars->order) {
                        f32 length = length_of(object->position);

                        if (best == 0 || length > longest) {
                            best = object;
                            longest = length;
                        }
                    }
                    entry++;
                }
                send(vars, best);
            }
        } else if (vars->wave == 3) {
            if (timer_tick_pal(&vars->timer)) {
                Moby *best = 0;
                s32 count = 0;
                entry = moby_group_lists[vars->group];

                while (!END_OF(vars->group, entry)) {
                    object = object_of(entry);

                    if (object == 0) {
                        break;
                    }
                    if (func_L15_00499000(object) != vars->order) {
                        count++;
                        if (rand_below_pal(count) == 0) {
                            best = object;
                        }
                    }
                    entry++;
                }
                send(vars, best);
            }
        }
    }
    if (moby->state != 12 && control_boss_defeat_counted == 0) {
        if (all_dead() && vars->health < vars->full * 0.95f) {
            control_boss_defeat_counted = 1;
            control_boss_defeat_count++;
        }
    }
    frame_queue_push(moby);
}
