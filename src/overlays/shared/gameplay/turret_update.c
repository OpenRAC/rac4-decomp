/* cflags: -mvu0-use-vf0-vf3 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct TurretVars TurretVars;
typedef struct Object Object;

struct Object {
    vu0_q f0;
    vu0_q position;
    u8 state;
    u8 pad21[0x34 - 0x21];
    u16 mode_flags;
    u8 pad36[0x38 - 0x36];
    u64 f38;
    u8 pad40[0xA8 - 0x40];
    void (*update_func)(Object *);
    TurretVars *pvars;
    u8 padB0[0xB8 - 0xB0];
    Object *parent;
    s16 class_id;
};

typedef struct {
    u8 pad0[0x18];
    Object *attacker;
    u8 pad1C[0x26 - 0x1C];
    s16 f26;
    u8 pad28[0x3B - 0x28];
    u8 f3B;
    u8 pad3C[0x46 - 0x3C];
    u8 f46;
} Record;

typedef struct {
    u8 pad0[0xA0];
    vu0_q position;
    u8 padB0[0x2318 - 0xB0];
    s32 weapon_id;
    u8 pad231C[0x26E4 - 0x231C];
    u8 *inventory;
    u8 pad26E8[0x2F10 - 0x26E8];
    s32 player_index;
} Player;

typedef struct {
    u8 pad0[4];
    void (*f4)(Object *, Player *, s32, s32, s32, s32);
    u8 pad8[0x10 - 0x8];
    void (*f10)(void);
} Handler;

typedef struct {
    u8 pad0[0x6A];
    u16 f6A;
    u8 pad6C[0x6E - 0x6C];
    u16 f6E;
} Info;

typedef struct {
    u8 pad0[0x14];
    s32 f14[(0x1F4 - 0x14) / 4];
    s32 f1F4[(0x24C - 0x1F4) / 4];
    s32 f24C[4];
    s32 f25C[4];
    s32 f26C;
    u8 pad270[0x2A0 - 0x270];
} Stats;

typedef struct {
    s32 pad0[3];
    s32 fC[26];
} Totals;

struct TurretVars {
    Record *f0;
    u8 pad4[0x50 - 0x4];
    Record f50;
    u8 pad98[0x1A4 - 0x50 - sizeof(Record)];
    Info f1A4;
    u8 pad214[0x224 - 0x1A4 - sizeof(Info)];
    u8 f224;
    u8 pad225;
    u16 f226;
    Object *walker;
    f32 heading;
    u8 pad230[0x254 - 0x230];
    Object *owner;
    u8 pad258[0x270 - 0x258];
    s16 f270;
    s16 f272;
    Object *ground_base;
    u8 pad278[0x3F8 - 0x278];
    f32 f3F8;
};

typedef struct {
    u8 pad0[0x10];
    u8 is_playing;
    u8 pad11[0x1C - 0x11];
    Object *moby;
} Sound;

extern Stats hero_stats[];
extern Totals mission_accuracy_stats;
extern Player *hero_pointers[];
extern s32 current_level;
extern s32 challenge_fail_count;
extern s32 multiplayer_match_mode;
extern s32 coop_campaign_active;

extern s32 mp_player_from_moby(s32 arg0);
extern void *class_vtable_get(s32 object_class, s32 selector, s32 unused);
extern s16 weapon_get_omega_mod(u8 *a0, s32 a1);
extern void turret_init(Object *, TurretVars *);
extern void message_request_if_not_shown(s32, s32, s32);
extern s32 gun_turret_handle_damage(Object *);
extern void turret_delete_walker(Object *, s32);
extern void moby_destroy_reward(Object *);
extern Sound *sound_from_handle(s16);
extern void sound_stop_handle(s32);
extern s32 sound_play_moby(s32, s32, void *);
extern void moby_delete(void *);
extern s32 func_L01_004FB6F0(Object *, TurretVars *);
extern void gun_turret_reset(Object *);
extern s32 turret_has_owner(Object *, TurretVars *);
extern void func_L01_004FBE10(Object *, TurretVars *);
extern s32 timer_tick_byte(void *);
extern void moby_set_state(void *, s32, s32);
extern void turret_update_orientation(Object *, TurretVars *);
extern s32 turret_aim_mount(Object *, TurretVars *);
extern void turret_update_barrels(Object *, TurretVars *, s32);
extern void turret_update_missile_barrels(Object *, TurretVars *, s32);
extern void recent_weapons_try_add_level(void *, s32, s32);
extern void gun_turret_update_shield(Object *, TurretVars *);
extern s32 moby_set_far_drawing(void *, f32, f32, f32);

/* The last of the fB8 parent links from o, following at most eight of them. */
#define TOP(o) \
    ((o)->parent != NULL \
     ? ((o)->parent->parent != NULL \
        ? ((o)->parent->parent->parent != NULL \
           ? ((o)->parent->parent->parent->parent != NULL \
              ? ((o)->parent->parent->parent->parent->parent != NULL \
                 ? ((o)->parent->parent->parent->parent->parent->parent != NULL \
                    ? ((o)->parent->parent->parent->parent->parent->parent->parent != NULL \
                       ? ((o)->parent->parent->parent->parent->parent->parent->parent->parent != NULL ? (o)->parent->parent->parent->parent->parent->parent->parent->parent : (o)->parent->parent->parent->parent->parent->parent->parent) \
                       : (o)->parent->parent->parent->parent->parent->parent) \
                    : (o)->parent->parent->parent->parent->parent) \
                 : (o)->parent->parent->parent->parent) \
              : (o)->parent->parent->parent) \
           : (o)->parent->parent) \
        : (o)->parent) \
     : (o))

/* Counts a kill with a weapon in the statistics of a local player. */
static inline void count_weapon(Player *pl, s32 kind) {
    s32 idx = pl->player_index;

    if (idx < 2) {
        hero_stats[idx].f14[kind]++;
    }
}

/* Counts a kill by the class of the weapon. */
static inline void count_class(Player *pl, s32 kind) {
    s32 idx = pl->player_index;

    if (idx < 2) {
        hero_stats[idx].f1F4[kind]++;
    }
}

/* Counts a kill with one of the special objects. */
static inline void count_special(Player *pl, s32 kind) {
    s32 idx = pl->player_index;

    if (idx < 2) {
        hero_stats[idx].f24C[kind]++;
        hero_stats[idx].f26C++;
    }
}

/* Counts a bonus kill. */
static inline void count_bonus(Player *pl, s32 kind) {
    s32 idx = pl->player_index;

    if (idx < 2) {
        hero_stats[idx].f25C[kind]++;
        hero_stats[idx].f26C++;
    }
}

/* The square root of the x lane; the sum and the root stay on the stack. */
static __inline__ vu0_q root_x(vu0_q sum) {
    vu0_q root, saved[2];

    root = vu0_sqrt(sum, saved);
    return root;
}

/* The distance between two points. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q d = vu0_square(vu0_sub_xyz(a, b));

    return vu0_read_x(root_x(vu0_sum_lo_xyz(d, vu0_ones())));
}

/* Whether the sound of a handle is still playing for an object. */
static inline s32 is_playing(s16 handle, Object *obj) {
    s32 playing = 0;
    Sound *sound = sound_from_handle(handle);

    if (sound != 0 && obj == sound->moby) {
        playing = sound->is_playing != 0;
    }
    return playing;
}

/* Stops the sound of a handle if it is still playing for an object. */
static inline void stop_sound(s16 *handle, Object *obj) {
    Sound *sound = sound_from_handle(*handle);

    if (sound != 0 && obj == sound->moby && sound->is_playing != 0) {
        sound_stop_handle(*handle);
        *handle = -1;
    }
}

/* Whether the object turned since old, or the one it rides on is moving. */
static inline s32 is_moving(TurretVars *vars, f32 old) {
    s32 moving = 0;

    if (old != vars->heading || (vars->walker != 0 && vars->walker->pvars->f3F8 != 0.0f)) {
        moving = 1;
    }
    return moving;
}

/* Credits the destruction of obj to the player who caused it. */
static inline void credit(Object *obj, Record *rec, Info *info) {
    Player *pl;
    Handler *h;
    s32 kind;
    s32 i;
    Player **cursor;
    Player *other;

    if (rec->attacker != 0 && TOP(rec->attacker) != NULL && TOP(rec->attacker)->class_id == 0x23F7) {
        pl = (Player *)mp_player_from_moby((s32)TOP(rec->attacker));
        if (pl != 0) {
            h = class_vtable_get(0x2682, 0, 0x28);
            if (rec->f46 == 0 || rec->f46 == 0xFF) {
                if (rec->attacker->class_id == 0x2052) {
                    if (h != 0 && h->f4 != 0) {
                        h->f4(obj, pl, 0, 1, 0, 0);
                    }
                    count_special(pl, 0);
                }
                if (rec->attacker->class_id == 0x253F) {
                    if (h != 0 && h->f4 != 0) {
                        h->f4(obj, pl, 0, 0, 1, 0);
                    }
                    count_special(pl, 3);
                }
                if (rec->attacker->class_id == 0x2064) {
                    if (h != 0 && h->f4 != 0) {
                        h->f4(obj, pl, 0, 0, 0, 1);
                    }
                    count_special(pl, 1);
                    count_bonus(pl, 1);
                }
                if (rec->attacker->class_id == 0x23FA) {
                    s32 slot = 1;

                    if (h != 0 && h->f4 != 0) {
                        h->f4(obj, pl, slot, 0, 0, 0);
                    }
                    count_weapon(pl, slot);
                }
            } else {
                kind = rec->f46;
                if (rec->attacker->class_id == 0x1B35 && kind == 0xC8) {
                    kind = pl->weapon_id;
                }
                if (h != 0 && h->f4 != 0) {
                    h->f4(obj, pl, kind, 0, 0, 0);
                }
                count_weapon(pl, kind);
                if (weapon_get_omega_mod(pl->inventory, kind) != 0) {
                    count_class(pl, weapon_get_omega_mod(pl->inventory, kind));
                }
            }
            mission_accuracy_stats.fC[pl->player_index]++;
        }
        return;
    } else if (rec->attacker != 0 && TOP(rec->attacker) != NULL && TOP(rec->attacker)->class_id == 0x268B) {
        Handler *g = class_vtable_get(0x2682, 0, 0x28);

        if (g != 0 && g->f10 != 0) {
            g->f10();
        }
        mission_accuracy_stats.fC[0]++;
        return;
    } else {
        if (info->f6A != 0) {
            cursor = hero_pointers;
            other = *cursor;
            for (i = 0; i < 10; i++) {
                if (other != 0 && weapon_get_omega_mod(other->inventory, other->weapon_id) == 7) {
                    Handler *g = class_vtable_get(0x2682, 0, 0x28);

                    if (g != 0 && g->f4 != 0) {
                        g->f4(obj, other, other->weapon_id, 0, 0, 0);
                    }
                    mission_accuracy_stats.fC[other->player_index]++;
                    return;
                }
                cursor++;
                other = *cursor;
            }
            return;
        }
        if (info->f6E != 0) {
            cursor = hero_pointers;
            other = *cursor;
            for (i = 0; i < 10; i++) {
                if (other != 0 && weapon_get_omega_mod(other->inventory, other->weapon_id) == 8) {
                    Handler *g = class_vtable_get(0x2682, 0, 0x28);

                    if (g != 0 && g->f4 != 0) {
                        g->f4(obj, other, other->weapon_id, 0, 0, 0);
                    }
                    mission_accuracy_stats.fC[other->player_index]++;
                    return;
                }
                cursor++;
                other = *cursor;
            }
            return;
        }
    }
}

/* Per-frame update of a destructible object: hint, destruction and credit, movement by state, sounds and drawing. */
void turret_update(Object *obj) {
    TurretVars *vars = obj->pvars;
    f32 old;
    s32 turn;
    s32 i;

    if (obj->state == 0) {
        turret_init(obj, vars);
        return;
    }
    if (current_level == 6 && vars->f224 != 0 && challenge_fail_count != 0 && (challenge_fail_count & 1) == 0) {
        Player **cursor = hero_pointers;
        Player *pl = *cursor;

        for (i = 0; i < 10; i++) {
            if (pl != 0 && distance(pl->position, obj->position) < 15.0f && multiplayer_match_mode == 0) {
                if (coop_campaign_active == 0) {
                    message_request_if_not_shown(0x2F45, 0x627, 2);
                } else if (coop_campaign_active == 1) {
                    message_request_if_not_shown(0x25A7, 2, 2);
                }
            }
            cursor++;
            pl = *cursor;
        }
    }
    if (gun_turret_handle_damage(obj)) {
        turret_delete_walker(obj, 1);
        if (vars->owner != 0) {
            Record *rec = &vars->f50;

            vars->owner->pvars->f0 = rec;
            vars->owner->f0 = obj->f0;
            vars->owner->position = vu0_add_z(vars->owner->position, vu0_const_x(0x3F800000));
            moby_destroy_reward(vars->owner);
            credit(obj, rec, &vars->f1A4);
        } else {
            moby_destroy_reward(obj);
        }
        if (vars->ground_base != 0) {
            vars->ground_base->f38 = obj->f38;
            vars->ground_base->state = 2;
            vars->ground_base->mode_flags &= ~2;
        }
        stop_sound(&vars->f270, obj);
        stop_sound(&vars->f272, obj);
        sound_play_moby(5, 0, obj);
        moby_delete(obj);
        return;
    }
    if (vars->f50.f3B == 1) {
        turret_delete_walker(obj, 0);
        moby_delete(obj);
        return;
    }
    if (obj == 0 || obj->state == 0xFE || obj->state == 0xFD) {
        turret_delete_walker(obj, 0);
        obj->mode_flags |= 2;
        return;
    }
    if (func_L01_004FB6F0(obj, vars) == 0) {
        return;
    }
    old = vars->heading;
    switch (obj->state) {
    case 1:
        gun_turret_reset(obj);
    case 2:
        if (turret_has_owner(obj, vars)) {
            func_L01_004FBE10(obj, vars);
        }
        break;
    case 3:
        if (timer_tick_byte(&vars->f226)) {
            moby_set_state(obj, 6, -1);
        }
        turret_update_orientation(obj, vars);
        break;
    case 6:
        turn = turret_aim_mount(obj, vars);
        turret_update_orientation(obj, vars);
        turret_update_barrels(obj, vars, turn);
        turret_update_missile_barrels(obj, vars, turn);
        recent_weapons_try_add_level(obj, 6, -1);
        break;
    }
    if (is_moving(vars, old)) {
        if (!is_playing(vars->f270, obj)) {
            vars->f270 = sound_play_moby(6, 4, obj);
        }
    } else {
        stop_sound(&vars->f270, obj);
    }
    if (vars->f50.f26 != 0) {
        if (vars->f50.f26 == 0x3C) {
            sound_play_moby(4, 0, obj);
        }
    }
    gun_turret_update_shield(obj, vars);
    if (vars->walker != 0) {
        vars->walker->update_func(vars->walker);
    } else {
        moby_set_far_drawing(obj, 24.0f, -1.0f, 0.0f);
        if (vars->ground_base != 0) {
            vars->ground_base->f38 = obj->f38;
        }
    }
}
