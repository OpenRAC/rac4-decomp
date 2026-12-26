/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 unk0[4];
    s32 owner;
    s32 flags;
    u8 kind;
    u8 effect;
    u16 source;
    s32 unk1C[3];
    s32 shooter;
    s32 unk2C;
} Damage;

typedef struct {
    vu0_q velocity;
    s32 owner;
    f32 damage;
    u8 pad18[0xC];
    s32 age;
    s32 unk28;
    s32 damage_flags;
    s32 shooter;
    s32 unk34;
    f32 distance;
    f32 speed;
    s32 colors[3];
    s32 player;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x8B];
    Vars *vars;
    u8 padB0[0xC];
    s16 class_id;
    u8 padBE[2];
    vu0_q side;
    vu0_q along;
    vu0_q up;
} Moby;

typedef struct {
    u8 pad0[0x18];
    Moby *moby;
    s32 unk1C;
    vu0_q position;
} Hit;

typedef struct {
    u8 pad0[0x2F14];
    s32 owner;
} Player;

extern s32 current_level_l01;
extern s32 multiplayer_match_mode;
extern s32 D_0021F218;
extern u8 draw_callbacks[4];
extern Hit D_L01_00242440;
extern Player *hero_pointers[];

extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, void *);
extern void callback_list_append_pal(void *, void (*)(void *), void *);
extern void moby_delete_pal(void *);
extern void func_00474368(void *, s32, s32);
extern void damage_record_init_pal(void *, void *, s32, f32, vu0_q);
extern void moby_damage_sphere(void *, vu0_q, s32, s32, f32, f32, f32, s32, s32);
extern void player_mobys_restore_collision_except(s32);
extern void player_mobys_clear_collision(void);
extern s32 coll_test_sphere(vu0_q *, s32, void *, void *, f32);
extern void energy_bolt_spawn_burst(vu0_q *, s32, s32, s32, f32, s32, s32);
extern void energy_bolt_draw(void *);

/* Stores a vector. */
static __inline__ void set_vec(vu0_q *out, vu0_q v) {
    *out = v;
}

/* v scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r;

    set_vec(&r, v);
    vu0_normalize(&r);
    return r;
}

/* The quaternion of a turn around an axis. */
static __inline__ void axis_quat(vu0_q *quat, vu0_q axis, f32 angle) {
    vu0_q unit = unit_of(axis);
    s32 vf15;
    vu0_q lanes = vu0_c60_apart(angle * 0.5f, vf15);

    *quat = vu0_sub_y_w(vu0_scale_xyz(unit, lanes), vu0_clear(), lanes);
}

/* A vector turned around an axis. */
static __inline__ void turn_about(vu0_q *out, vu0_q in, vu0_q axis, f32 angle) {
    vu0_q quat;

    axis_quat(&quat, axis, angle);
    *out = vu0_spin_back(in, vu0_scale(quat, vu0_root2_x()));
}

/* The player object behind a player index, -1 for none. */
static __inline__ s32 owner_of(s32 index) {
    if (index >= 0) {
        Player *player = hero_pointers[index];

        index = player ? player->owner : -1;
    } else {
        index = -1;
    }
    return index;
}

/* The player object behind a player index; the index stays as it is. */
static __inline__ s32 owner_at(s32 index) {
    s32 owner = -1;

    if (index >= 0) {
        Player *player = hero_pointers[index];

        if (player) {
            owner = player->owner;
        }
    }
    return owner;
}

/* Whether the last hit was a live object of one of the two shielded classes. */
static __inline__ s32 hit_shield(Hit *hit) {
    Moby *moby = hit->moby;
    s32 valid = 0;

    if (moby != 0 && moby->state != 0xFE && moby->state != 0xFD && (moby->class_id == 0x186D || moby->class_id == 0x10A9)) {
        valid = 1;
    }
    return (u8)valid;
}

/* Looks for a hit between two points; a shield that is up is told. */
static __inline__ s32 find_hit(vu0_q *from, vu0_q *to, s32 flags, void *skip, void *damage, s32 player) {
    s32 hit;

    player_mobys_restore_collision_except(owner_at(player));
    hit = coll_test_line(from, to, flags, skip, damage);
    if (hit) {
        if (hit_shield(&D_L01_00242440)) {
            Moby *shield = D_L01_00242440.moby;

            if ((u8)(shield->state ^ 3) == 0) {
                func_00474368(shield, 4, -1);
            }
        }
    }
    player_mobys_clear_collision();
    return hit;
}

/* Damages everything within a radius of a point. */
static __inline__ void blast(vu0_q *position, s32 flags, void *skip, void *damage, f32 radius, s32 player) {
    player_mobys_restore_collision_except(owner_of(player));
    coll_test_sphere(position, flags, skip, damage, radius);
    player_mobys_clear_collision();
}

/* The bolt's push, faster by a factor and with a weight. */
static __inline__ vu0_q push_of(vu0_q velocity, vu0_q factor, vu0_q weight) {
    return vu0_set_w(vu0_scale_xyz(velocity, factor), weight);
}

/* Moves an energy bolt, damages what it hits, bursts at the end and removes it after a while. */
void energy_bolt_update(Moby *moby) {
    Vars *vars = moby->vars;
    void *skip = moby;

    if ((u32)vars->shooter != 0xFFFFFFFF) {
        skip = (void *)vars->owner;
    }
    if (++vars->age >= 0x3A) {
        if (multiplayer_match_mode == 1) {
            moby_delete_pal(moby);
            return;
        }
        moby_damage_sphere(moby, moby->position, vars->damage_flags, 0, 0.6f, vars->damage, 0.0f, 1, 0);
        func_00474368(moby, 1, -1);
    }
    {
        Damage direct;
        Damage hit;
        struct {
            vu0_q position;
        } next;

        switch (moby->state) {
        case 0: {
            s32 player;

            vars->distance += vars->speed;
            next.position = vu0_add_xyz(moby->position, vars->velocity);
            damage_record_init_pal(&direct, moby, vars->damage_flags, vars->damage, vars->velocity);
            direct.source = moby->class_id;
            direct.owner = vars->owner;
            direct.shooter = vars->shooter;
            direct.kind = 0;
            direct.effect = 1;
            player = vars->player;
            if (multiplayer_match_mode != 1) {
                damage_record_init_pal(&hit, moby, vars->damage_flags, vars->damage, push_of(vars->velocity, vu0_const_x(0x40000000), vu0_w_bits(0x45AFDF66)));
                hit.kind = 0;
                if (multiplayer_match_mode == 1 || ((current_level_l01 == 10 || current_level_l01 == 30) && D_0021F218 == 4)) {
                    hit.effect = 1;
                } else {
                    hit.effect = 3;
                }
                hit.source = moby->class_id;
                if (multiplayer_match_mode == 1) {
                    hit.flags = 0x801;
                }
                hit.owner = vars->owner;
                hit.shooter = vars->shooter;
                if (find_hit(&moby->position, &next.position, 0, skip, &hit, player)) {
                    func_00474368(moby, 1, -1);
                    return;
                }
            } else if (find_hit(&moby->position, &next.position, 0, skip, &direct, player)) {
                if (D_L01_00242440.moby != 0) {
                    if ((s32)D_L01_00242440.moby != vars->owner) {
                        damage_record_init_pal(&hit, moby, vars->damage_flags, vars->damage, push_of(vars->velocity, vu0_const_x(0x40000000), vu0_w_bits(0x45AFDF66)));
                        hit.kind = 0;
                        if (multiplayer_match_mode == 1 || ((current_level_l01 == 10 || current_level_l01 == 30) && D_0021F218 == 4)) {
                            hit.effect = 1;
                        } else {
                            hit.effect = 3;
                        }
                        hit.source = moby->class_id;
                        if (multiplayer_match_mode == 1) {
                            hit.flags = 0x801;
                        }
                        hit.owner = vars->owner;
                        hit.shooter = vars->shooter;
                        blast(&D_L01_00242440.position, 0, moby, &hit, 1.0f, -1);
                        func_00474368(moby, 1, -1);
                        return;
                    }
                } else {
                    damage_record_init_pal(&hit, moby, vars->damage_flags, vars->damage, push_of(vars->velocity, vu0_const_x(0x40400000), vu0_w_bits(0x45AFDF66)));
                    hit.kind = 0;
                    if (multiplayer_match_mode == 1 || ((current_level_l01 == 10 || current_level_l01 == 30) && D_0021F218 == 4)) {
                        hit.effect = 1;
                    } else {
                        hit.effect = 3;
                    }
                    hit.source = moby->class_id;
                    hit.owner = vars->owner;
                    hit.shooter = vars->shooter;
                    blast(&D_L01_00242440.position, 0, skip, &hit, 2.0f, player);
                    func_00474368(moby, 1, -1);
                    return;
                }
            }
            moby->position = next.position;
            break;
        }
        case 1:
            if (vars->colors[2] == (s32)0x80803010) {
                energy_bolt_spawn_burst(&moby->position, 0x803B0612, 0x80DA5615, 0x64FFFFFF, 5.85f, 0x507030FF, 0x320000FF);
            } else {
                energy_bolt_spawn_burst(&moby->position, 0x80130556, 0x809E3ABF, 0x64FFFFFF, 4.95f, 0x507030FF, 0x320000FF);
            }
            moby_delete_pal(moby);
            return;
        }
    }
    turn_about(&moby->up, moby->up, moby->along, 0.0f);
    turn_about(&moby->side, moby->side, moby->along, 0.0f);
    callback_list_append_pal(draw_callbacks, energy_bolt_draw, moby);
}
