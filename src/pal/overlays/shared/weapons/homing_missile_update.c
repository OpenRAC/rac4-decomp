/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct Moby Moby;

typedef struct {
    f32 f0;
    u8 pad4[0x8];
    s32 launcher_joint;
    s16 flight_frames;
    s16 f12;
    f32 progress;
    f32 f18;
    u8 pad1C[0x4];
    s32 f20;
    s32 f24;
    u8 pad28[0x8];
    f32 f30;
    f32 f34;
    f32 progress_step;
    Moby *target;
    Moby *jump_target;
    f32 jump_progress;
    f32 jump_step;
    u8 pad4C[0xC];
    Moby *launcher;
    f32 f5C;
    s32 f60;
    s32 f64;
    s32 f68;
    s32 f6C;
    f32 f70;
    f32 f74;
    f32 f78;
    u8 pad7C[0x4];
    vu0_q local_offset;
    vu0_q f90;
    vu0_q fA0;
    vu0_q fB0;
    vu0_q fC0;
    u8 padD0[0x10];
    vu0_q fE0;
    u8 padF0[0x20];
    s32 f110;
    s32 f114;
    u8 f118;
    u8 pad119[0x7];
    vu0_q f120;
    vu0_q f130;
} MissileVars;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 f20;
    u8 pad21[0x13];
    u16 mode_flags;
    u16 f36;
    u8 pad38[0x60];
    s32 collision;
    u8 pad9C[0x10];
    MissileVars *vars;
    u8 padB0[0x8];
    Moby *parent;
    s16 class_id;
};

/* Whether an object is no more. */
#define IS_GONE(o) ((o) == 0 || (o)->f20 == 0xFE || (o)->f20 == 0xFD)

typedef struct {
    u8 pad0[0x14];
    s32 flags;
    u8 pad18[0x10];
    s32 f28;
    u8 pad2C[0x4];
} DamageRecord;

typedef struct {
    u32 id;
    u8 pad4[0x14C];
    vu0_q f150;
    u8 pad160[0x246C];
    s32 state;
    u8 pad25D0[0x4];
    s32 state_type;
    u8 pad25D8[0x93C];
    s32 team;
} Player;

typedef struct {
    u8 pad0[0x18];
    Moby *moby;
} Hit;

typedef struct {
    u8 f0[6];
    u8 f6;
} Flags;
extern Flags D_0021DEB8;
extern s32 multiplayer_match_mode;
extern u32 guber_uid_type_shift;
extern u32 guber_uid_type_mask;
extern s32 draw_callbacks;
extern s32 D_L00_00222390[2];
extern Hit trace_result;
extern Player *hero_pointers_pal[];

extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, void *);
extern void callback_list_append_pal(void *, void (*)(Moby *), Moby *);
extern s32 timer_tick_short(s16 *);
extern s32 color_mix_pal(s32, s32, f32);
extern void moby_delete_pal(Moby *);
extern void moby_joint_world_matrix_pal(Moby *, s32, vu0_q *);
extern f32 rand_range_pal(f32, f32);
extern f32 rand_range_signed_pal(f32, f32);
extern void func_00474368(Moby *, s32, s32);
extern void damage_record_init_pal(void *, void *, s32, vu0_q, f32);
extern f32 lerp_float_pal(f32, f32, f32);
extern f32 math_approach(f32 *, f32, f32);
extern void player_mobys_restore_collision_except(s32);
extern void player_mobys_clear_collision(void);
extern Player *moby_get_guber(Moby *);
extern s32 missile_hit_impact(Moby *, MissileVars *);
extern void missile_update_target_point(Moby *, MissileVars *);
extern void missile_move(Moby *, MissileVars *);
extern void missile_update_trail(Moby *, MissileVars *);
extern void missile_push_trail_end(Moby *, MissileVars *, s32, vu0_q);
extern void missile_trail_redirect_ends(Moby *, MissileVars *);
extern s32 missile_jump_to_group_member(Moby *, MissileVars *);
extern void missile_explode(Moby *, MissileVars *, vu0_q);
extern void missile_draw(Moby *);
extern void missile_draw_charge_rings(Moby *);

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;
    vu0_q sum = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* The length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc), saved));
}

/* A vector times a number. */
static __inline__ vu0_q scaled(vu0_q v, f32 k) {
    return vu0_scale_xyz(v, vu0_float_x(k));
}

static __inline__ f32 ratio(f32 a, f32 b) {
    return a / b;
}

/* The way from one point to another. */
static __inline__ vu0_q away(const vu0_q *from, const vu0_q *to) {
    vu0_q a = *from;

    return vu0_sub_xyz(*to, a);
}

/* The point t of the way from a to b. */
static __inline__ vu0_q between(vu0_q a, vu0_q b, const f32 *t) {
    return vu0_lerp_xyz(a, b, vu0_load_x(*t));
}

/* Leaves the missile's place at its launcher and gives it a push along its barrel. */
static __inline__ void push_from(Moby *moby, MissileVars *vars) {
    vu0_q rows[4];
    vu0_q way[1];

    moby_joint_world_matrix_pal(vars->launcher, vars->launcher_joint, rows);
    vars->fB0 = rows[3];
    way[0] = vu0_turn4(vars->local_offset, rows);
    missile_push_trail_end(moby, vars, 1, way[0]);
}

/* The player object behind a player index, -1 for none. */
static __inline__ s32 owner_of(s32 index) {
    if (index >= 0) {
        Player *player = hero_pointers_pal[index];

        index = player ? player->team : -1;
    } else {
        index = -1;
    }
    return index;
}

/* Whether the last hit was a live object of one of the two shielded classes. */
static __inline__ s32 hit_shield(Hit *hit) {
    Moby *moby = hit->moby;
    s32 valid = 0;

    if (moby != 0 && moby->f20 != 0xFE && moby->f20 != 0xFD && (moby->class_id == 0x186D || moby->class_id == 0x10A9)) {
        valid = 1;
    }
    return (u8)valid;
}

/* Looks for a hit between two points; a shield that is up is told. */
static __inline__ s32 find_hit(vu0_q *from, vu0_q *to, s32 flags, void *skip, void *damage, s32 player) {
    s32 hit;

    player_mobys_restore_collision_except(owner_of(player));
    hit = coll_test_line(from, to, flags, skip, damage);
    if (hit) {
        if (hit_shield(&trace_result)) {
            Moby *shield = trace_result.moby;

            if ((u8)(shield->f20 ^ 3) == 0) {
                func_00474368(shield, 4, -1);
            }
        }
    }
    player_mobys_clear_collision();
    return hit;
}

/* The player that an object belongs to, 0 for none. */
static __inline__ Player *player_of(Moby *moby) {
    Player *object = moby_get_guber(moby);
    Player *player = 0;

    if (object != 0) {
        player = ((object->id & guber_uid_type_mask) >> guber_uid_type_shift) == 0 ? object : 0;
    }
    return player;
}

/* Updates a homing missile: it starts from its launcher, flies after its target or jumps over to another missile, and
   ends its flight at what it hits. */
void homing_missile_update(Moby *moby) {
    MissileVars *vars = moby->vars;
    DamageRecord damage;
    DamageRecord *hit;
    struct {
        vu0_q q;
    } start;

    start.q = moby->position;
    if (vars->target != 0 && (IS_GONE(vars->target) || ((vars->target->mode_flags & 2) && !(vars->target->f36 & 2)) || vars->target->collision == 0)) {
        vars->target = 0;
    }
    if (vars->jump_target != 0 && IS_GONE(vars->jump_target)) {
        vars->jump_target = 0;
    }
    if (multiplayer_match_mode == 1 || moby->parent == 0 || moby->parent->class_id == 0x2722) {
        damage_record_init_pal(&damage, moby, 0x801, *(vu0_q *)D_L00_00222390, vars->f34);
    } else {
        damage_record_init_pal(&damage, moby, 0x800, *(vu0_q *)D_L00_00222390, vars->f34);
    }
    if (multiplayer_match_mode != 1 && D_0021DEB8.f6 != 0) {
        damage.flags |= 0x400;
    }
    hit = &damage;
    damage.f28 = vars->f20;
    switch (moby->f20) {
    case 1:
    case 2:
        if (++vars->flight_frames >= 37 || IS_GONE(vars->launcher) || (vars->launcher->mode_flags & 2)) {
            vars->f18 = 1.0f;
            vars->f118 = 1;
            if (IS_GONE(vars->launcher) || (vars->launcher->mode_flags & 2)) {
                vars->fC0 = vu0_resize_copy(vars->f130, vars->f0);
                vars->launcher = 0;
            } else {
                vu0_q way[1];
                vu0_q rows[4];

                moby_joint_world_matrix_pal(vars->launcher, vars->launcher_joint, rows);
                way[0] = vu0_turn4(vars->local_offset, rows);
                vars->fC0 = way[0];
            }
            if (moby->f20 == 2) {
                vars->flight_frames = 50;
                func_00474368(moby, 5, -1);
            } else {
                func_00474368(moby, 3, -1);
            }
        } else {
            vars->f18 = ratio(vars->flight_frames, 37.0f);
            if (moby->f20 == 2) {
                vars->progress = vars->progress + vars->progress_step > 1.0f ? 1.0f : vars->progress + vars->progress_step;
            }
        }
        missile_update_target_point(moby, vars);
        missile_move(moby, vars);
        if (moby->f20 != 2 && moby->f20 != 5) {
            if (find_hit(&start.q, &moby->position, 0x1000, vars->launcher, hit, vars->f24) && missile_hit_impact(moby, vars)) {
                func_00474368(moby, 2, -1);
            }
        }
        if (vars->launcher != 0) {
            push_from(moby, vars);
            vars->f110 = color_mix_pal(vars->f60, vars->f64, vars->f18);
            vars->f114 = color_mix_pal(vars->f68, vars->f6C, vars->f18);
        }
        break;
    case 3:
    case 4:
        if (missile_jump_to_group_member(moby, vars)) {
            break;
        }
        if (++vars->flight_frames >= 501) {
            moby_delete_pal(moby);
            return;
        }
        missile_update_target_point(moby, vars);
        missile_move(moby, vars);
        missile_update_trail(moby, vars);
        if (find_hit(&start.q, &moby->position, 0x1000, vars->launcher, hit, vars->f24) && missile_hit_impact(moby, vars)) {
            vars->flight_frames = 50;
            func_00474368(moby, 5, -1);
            break;
        }
        if (moby->f20 != 4 && vars->flight_frames >= 43) {
            vu0_q gap = away(&moby->position, &vars->f90);
            f32 distance = length_of(gap);
            vu0_q way;

            gap = scaled(gap, 1.0f / distance);
            if (vars->target != 0) {
                Player *player;

                if (distance > 25.0f) {
                    math_approach(&vars->f70, 0.6f, 0.018000001f);
                } else if (distance < 5.0f) {
                    vars->f70 = 0.9f;
                } else {
                    vars->f70 = lerp_float_pal(0.9f, 0.6f, ratio(distance - 5.0f, 20.0f));
                }
                player = player_of(vars->target);
                if (player != 0) {
                    if (player->state == 0x7D) {
                        vars->f70 += 0.45f;
                    }
                    if (player->state_type == 4) {
                        vars->f70 += 0.01f;
                    }
                    vars->f70 += ratio(length_of(player->f150), 0.16000001f) * 0.001f;
                }
            } else {
                vars->f70 = -0.1f;
            }
            way = vars->fA0;
            vu0_normalize(&way);
            if (dot(gap, way) < vars->f70) {
                if (vars->target != 0) {
                    vars->target = 0;
                } else {
                    vars->f74 = rand_range_pal(-0.005235988f, -0.0010471976f);
                    vars->f78 = rand_range_signed_pal(0.00069813174f, 0.0034906587f);
                    func_00474368(moby, 4, -1);
                }
            }
        }
        break;
    case 5:
        timer_tick_short(&vars->flight_frames);
        missile_update_target_point(moby, vars);
        missile_move(moby, vars);
        missile_update_trail(moby, vars);
        vars->progress += vars->progress_step;
        if (vars->progress >= 1.0f) {
            vars->progress = 1.0f;
            func_00474368(moby, 9, -1);
        }
        break;
    case 6:
    case 7:
    case 8: {
        MissileVars *theirs = vars->jump_target->vars;

        if (vars->jump_target->class_id != 0x2052 || theirs == 0) {
            if (vars->f12 == 0) {
                missile_explode(moby, vars, moby->position);
            }
            func_00474368(moby, 10, -1);
            break;
        }
        start.q = between(moby->position, vars->f90, &vars->jump_progress);
        theirs->flight_frames = theirs->flight_frames < 12 ? 12 : theirs->flight_frames;
        missile_update_target_point(moby, vars);
        if (moby->f20 == 8) {
            f32 next;

            moby->position = vars->f90;
            next = vars->progress + vars->progress_step;
            if (next < 1.0f) {
                vars->progress = next;
            } else {
                if (vars->f12 >= 100) {
                    moby_delete_pal(moby);
                    return;
                }
                func_00474368(moby, 10, -1);
            }
        } else {
            vars->jump_progress += vars->jump_step;
            if (vars->jump_progress >= 1.0f) {
                vars->jump_progress = 1.0f;
                moby->position = vars->f90;
                if (vars->f12 == 0) {
                    missile_explode(moby, vars, moby->position);
                }
                func_00474368(moby, 8, -1);
            }
            missile_move(moby, vars);
        }
        missile_update_trail(moby, vars);
        if (moby->f20 == 6) {
            struct { vu0_q q; } ahead;

            ahead.q = between(moby->position, vars->f90, &vars->jump_progress);
            if (find_hit(&start.q, &ahead.q, 0x1000, vars->launcher, hit, vars->f24)) {
                missile_explode(moby, vars, ahead.q);
                func_00474368(moby, 7, -1);
            }
        }
        break;
    }
    case 9:
        missile_update_target_point(moby, vars);
        missile_move(moby, vars);
        if (timer_tick_short(&vars->flight_frames)) {
            if (vars->f12 >= 100) {
                moby_delete_pal(moby);
                return;
            }
            func_00474368(moby, 10, -1);
        }
        break;
    case 10:
        if (timer_tick_short(&vars->flight_frames) && vars->f12 >= 100) {
            moby_delete_pal(moby);
            return;
        }
        break;
    }
    if (vars->f12 != 0 && vars->f12 < 100) {
        vars->f12++;
        if (vars->jump_target != 0) {
            MissileVars *theirs = vars->jump_target->vars;

            if (vars->f5C < theirs->f30) {
                vars->f12 += (s32)(theirs->f30 - vars->f5C);
            }
        }
        callback_list_append_pal(&draw_callbacks, missile_draw_charge_rings, moby);
    }
    if (moby->f20 != 8 && moby->f20 != 9 && moby->f20 != 10) {
        if (vars->jump_target != 0) {
            vars->fE0 = between(moby->position, vars->f90, &vars->jump_progress);
        } else {
            vars->fE0 = moby->position;
        }
        vars->f120 = vars->fB0;
        missile_trail_redirect_ends(moby, vars);
        if (vars->f12 == 0 || vars->f12 >= 100) {
            callback_list_append_pal(&draw_callbacks, missile_draw, moby);
        }
    }
}
