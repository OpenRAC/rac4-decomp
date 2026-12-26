/* cflags: -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef union {
    vu0_q q;
    f32 f[4];
} Vec;

typedef struct Hero Hero;
typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x3C];
    s32 (*set_state)(Hero *, s32, s32, s32, s32);
    void (*f40)(Hero *, vu0_q *, s32, s32, s32);
    u8 pad44[8];
    s32 (*player_index)(Hero *);
} HeroMethods;

typedef struct {
    u8 pad0[0x49];
    u8 f49;
} MobyVars;

struct Moby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[0x2C - 0x20];
    u8 hit;
    u8 pad2D;
    s16 f2E;
    u8 pad30[4];
    u16 flags;
    u8 pad36[0x68 - 0x36];
    s8 team;
    u8 pad69[0xAC - 0x69];
    MobyVars *vars;
    u8 padB0[8];
    Moby *parent;
    s16 classId;
};

typedef struct {
    u8 pad0[0x10];
    Vec pos;
    Moby *source;
    s32 flags;
    u8 type;
    u8 damage_type;
    u8 pad2A[2];
    f32 damage;
    s32 flags2;
    u8 pad34[8];
    Moby *target;
} Hit;

typedef struct {
    u8 pad0[0x26];
    s16 f26;
    u8 pad28[0x38 - 0x28];
} WeaponData;

typedef struct {
    s32 f0;
    u8 pad4[0x2DC - 4];
    s16 kind;
} Vehicle;

typedef struct {
    u8 pad0[0x2F10];
    s32 index;
} OtherHero;

typedef struct {
    s32 mask;
    u8 pad4[0x266D - 4];
    u8 local;
} Owner;

typedef struct {
    u8 pad0[0x3C];
    s32 f3C;
} Camera;

typedef struct {
    u8 pad0[0x1E];
    u8 multiplier_level;
    u8 f1F;
} PlayerProgress;

typedef struct {
    u8 pad0[0x2C4];
    u16 count[8][9];
} Counts;

typedef struct {
    u8 pad0[4];
    s32 damage;
    u8 pad8[0x2A0 - 8];
} PlayerStat;

struct Hero {
    u8 pad0[0x14];
    HeroMethods *ops;
    u8 pad18[8];
    vu0_q m[4];
    u8 pad60[0xA0 - 0x60];
    vu0_q pos;
    u8 padB0[0x130 - 0xB0];
    Vec vel;
    u8 pad140[0x150 - 0x140];
    Vec vel2;
    u8 pad160[0x39C - 0x160];
    s16 invulnerable_timer;
    u8 pad39E[0x3BA - 0x39E];
    s16 input_lock_timer;
    u8 pad3BC[0x3DA - 0x3BC];
    s16 hit_pause_timer;
    u8 pad3DC[0x410 - 0x3DC];
    s16 reveal_timer;
    u8 pad412[2];
    s16 poison_timer;
    s16 slow_timer;
    u8 pad418[2];
    s16 spark_timer;
    u8 pad41C[4];
    s16 h420;
    s16 hit_immunity_timer;
    u8 pad424[0x437 - 0x424];
    u8 b437;
    u8 pad438[0x4FE - 0x438];
    s16 rail_hit_pending;
    u8 pad500[0x534 - 0x500];
    Hit *rail_pending_hit;
    u8 pad538[0x25C4 - 0x538];
    f32 scale;
    u8 pad25C8[4];
    s32 state;
    u8 pad25D0[4];
    s32 type;
    u8 pad25D8[0x266D - 0x25D8];
    u8 local;
    u8 pad266E[0x2DF4 - 0x266E];
    Moby *attacker;
    OtherHero *killer;
    Moby *poison_source;
    s32 poison_weapon;
    u8 poison_hit_pending;
    u8 b2E05;
    u8 pad2E06[0x2E20 - 0x2E06];
    f32 health;
    u8 pad2E24[0x2E78 - 0x2E24];
    s32 attacker_uid;
    s32 hit_weapon;
    f32 protected_damage;
    u8 pad2E84[0x2EBC - 0x2E84];
    s32 f2EBC;
    u8 pad2EC0[0x2ED5 - 0x2EC0];
    s8 attacker_team;
    u8 pad2ED6[0x2EF0 - 0x2ED6];
    Moby *moby;
    Vehicle *vehicle;
    u8 pad2EF8[4];
    vu0_q *view_camera;
    void *pad2F00;
    u8 pad2F04[0x2F10 - 0x2F04];
    s32 index;
    u8 pad2F14[4];
    s32 seat_state;
    u8 pad2F1C[0x2FB4 - 0x2F1C];
    s32 f2FB4;
};

extern s32 game_state;
extern s32 is_online_game;
extern s32 D_0021EDD8;
typedef struct {
    f32 rate;
} Rate;

extern Rate seconds_per_frame;
s32 D_00220BB8 = 1;
extern s32 object_id_type_shift;
extern u32 object_id_type_mask;
extern Hit damage_queue[];
extern PlayerProgress player_progress;
extern PlayerStat hero_stats[];
extern Counts match_stats;

extern void hero_update_status_effects(Hero *);
extern void hero_clear_last_attacker(Hero *);
extern Moby *moby_get_damage_vars(Moby *);
extern s32 game_is_challenge_mode(void);
extern void hud_multiplier_set_forward(s32, s32);
extern s32 hero_record_attacker(Hero *, Moby *, s32);
extern Owner *guber_find_by_id(s32);
extern s32 weapon_get_stat_column(u32);
extern WeaponData *omega_mod_def_get(s32);
extern s32 random_next_int(void);
extern void *guber_event_find(Hero *, s32, s32);
extern void *guber_event_create(Hero *, s32, s32, s32);
extern void guber_event_write(void *, void *, s32);
extern void hero_take_damage(Hero *, f32);
extern void hero_stop_moby_loop_sounds(Hero *);
extern Hit *moby_damage_get(Moby *, s32, s32);
extern void rumble_start_id(s32, void *);
extern void hero_play_sound(Hero *, s32, s32);
extern void camera_shake_in_range(s32, vu0_q, s32, f32, f32, f32);
extern void hero_shape_knockback(Hero *, vu0_q *, f32, f32, s32);
extern void hero_scale_point_height(Hero *, vu0_q *, vu0_q *, f32);
extern vu0_q vector_limit_length(vu0_q, f32);
extern void moby_flash_hit_tint(Moby *, s32 *);

/* The product of a per-frame rate, a value and the hero's scale. */
static __inline__ f32 scaled(f32 rate, f32 value, f32 step) {
    return rate * value * step;
}

/* The queued hit of a moby, or 0 when it has none. */
static __inline__ Hit *hit_of(Moby *moby) {
    Hit *hit = 0;
    if (moby->hit != 0xFF)
        hit = &damage_queue[moby->hit];
    return hit;
}

/* The hit returned by `moby_damage_get` for the mask, only when the moby's queued hit is aimed at
   it. */
static __inline__ Hit *queued_hit(Moby *moby, s32 mask, s32 preserve) {
    if (moby->hit == 0xFF || damage_queue[moby->hit].target != moby)
        return 0;
    return moby_damage_get(moby, mask, preserve);
}

/* Whether none of the mask's bits is set in flags. */
static __inline__ s32 lacks(s32 flags, s32 mask) {
    return (flags & mask) == 0;
}

/* Appends one byte to a guber event. */
static __inline__ void put_byte(void *event, u8 value) {
    u8 b = value;
    guber_event_write(event, &b, 1);
}

/* The direction (-1, 0, 0) of the hero in world space. */
static __inline__ void push_back(Hero *hero, vu0_q *out) {
    vu0_q p[1];

    vu0_q xy = vu0_pair_const_q(0xBF800000, 0);
    vu0_q zw = vu0_pair_const_q(0, 0);

    *out = pcpyld_asm(zw, xy);
    p[0] = vu0_turn4(*out, hero->m);
    *out = p[0];
}

/* The last moby up the chain of parents, eight steps at most. */
static __inline__ Moby *root_of(Moby *m) {
    Moby *p1, *p2, *p3, *p4, *p5, *p6, *p7, *p8;

    return (p1 = m->parent) == 0 ? m
         : (p2 = p1->parent) == 0 ? p1
         : (p3 = p2->parent) == 0 ? p2
         : (p4 = p3->parent) == 0 ? p3
         : (p5 = p4->parent) == 0 ? p4
         : (p6 = p5->parent) == 0 ? p5
         : (p7 = p6->parent) == 0 ? p6
         : (p8 = p7->parent) == 0 ? p7 : p8;
}

/* Whether a moby is of class 0x1097 and has byte 0x49 of its pvars set. */
static __inline__ s32 carried_by_vehicle(Moby *moby) {
    return moby != 0 && moby->classId == 0x1097 && moby->vars != 0 && moby->vars->f49 != 0;
}

/* Creates a death event of the given kind with the killer's player index, or 0xFF for none, and
   a second byte of 0x2D or 0xF, then forgets the killer. */
static __inline__ void send_death(Hero *hero, s32 kind) {
    void *msg = guber_event_create(hero, kind, 0, 0);

    if (hero->killer != 0)
        put_byte(msg, hero->killer->index);
    else
        put_byte(msg, 0xFF);
    if (hero->b2E05 != 0)
        put_byte(msg, 0x2D);
    else
        put_byte(msg, 0xF);
    hero->killer = 0;
}

/* Handles the hit pending on the hero's moby; returns 1 when the hit counts. */
s32 hero_handle_hit(Hero *hero, s32 apply) {
    Hit *hit;
    Moby *source;
    Moby *source_root;
    Moby *record;
    Moby *root_vars;
    s32 forced;
    s32 overflow;
    s32 light;
    f32 full_damage;
    s32 special;
    s32 held;
    s32 team;
    s32 big;
    vu0_q push;

    if (hero->h420 != 0)
        return 0;
    if (hero->type == 0x14)
        return 0;
    if (hero->state == 0x7A)
        return 0;
    if (hero->state == 0x71)
        return 0;
    if (game_state != 0)
        return 0;
    if (hero->hit_immunity_timer != 0)
        return 0;
    hero_update_status_effects(hero);
    if (hero->state == 0x31)
        return 0;
    if (hero->invulnerable_timer == 0 && 0.0f < hero->health && hero->state != 6 && hero->state != 0x16
        && hero->state != 0x98 && hero->state != 0x8E)
        hero_clear_last_attacker(hero);
    team = -1;
    if (hero->moby->hit == 0xFF)
        return 0;
    hit = hit_of(hero->moby);
    source = hit->source;
    if (source == 0)
        return 0;
    if (hit->target != hero->moby)
        return 0;
    if (!(hit->flags & 9))
        return 0;
    forced = (hit->flags >> 3) & 1;
    overflow = 0;
    full_damage = 0.0f;

    if (!forced) {
        if (!(source->classId == 0x1099 || source->classId == 0x1095
              || (source->classId == 0x23FA && hero->hit_weapon == 1))) {
            if ((hero->type == 7 || hero->invulnerable_timer != 0) && !(hit->flags2 & 0x200)) {
                if (!(hit->damage > hero->protected_damage))
                    return 0;
                full_damage = hit->damage;
                overflow = 1;
                hit->damage = full_damage - hero->protected_damage;
            }
        }
    }
    if (is_online_game == 0 && D_0021EDD8 == 0) {
        if (!forced) {
            if (!(source != 0 && (source->classId == 0x1099 || (source->classId == 0x23FA && hero->hit_weapon == 1)))) {
                if (hero->type == 7 || hero->invulnerable_timer != 0) {
                    if (!(hit->damage > hero->protected_damage))
                        return 0;
                    full_damage = hit->damage;
                    overflow = 1;
                    hit->damage = full_damage - hero->protected_damage;
                }
            }
        }
    }
    if (!forced && source != 0 && source->classId == 0x23FA && hero->hit_weapon == 1) {
        if (hero->invulnerable_timer >= 0x29)
            return 0;
        if (hit != 0 && hit->damage_type == 3 && hero->protected_damage == hit->damage)
            return 0;
    }
    if (is_online_game == 0 && D_0021EDD8 == 1) {
        source_root = source;
        while (source_root->parent != 0)
            source_root = source_root->parent;
        root_vars = moby_get_damage_vars(source_root);
        if (root_vars != 0) {
            Moby *own_vars = moby_get_damage_vars(hero->moby);
            if (source_root->classId == 0x23F7 && root_vars->f2E == own_vars->f2E)
                return 0;
        }
    }
    if (hit->damage != 0.0f && game_is_challenge_mode()) {
        player_progress.multiplier_level = 0;
        player_progress.f1F = 0;
        hud_multiplier_set_forward(hero->ops->player_index(hero), player_progress.multiplier_level + 1);
        if (is_online_game == 0 && D_0021EDD8 == 1) {
            hud_multiplier_set_forward(0, player_progress.multiplier_level + 1);
            hud_multiplier_set_forward(1, player_progress.multiplier_level + 1);
        }
    }
    if (hit->damage != 0.0f) {
        s32 damage = hit->damage;

        if (hero->index < 2)
            hero_stats[hero->index].damage += damage;
    }
    if (D_00220BB8 != 0 && !hero_record_attacker(hero, source, forced) && !forced)
        return 0;
    if (hero->poison_hit_pending && (hit->flags & 0x200)) {
        hero->poison_hit_pending = 0;
        hero->hit_weapon = hero->poison_weapon;
    }
    {
        Moby *src = hit->source;
        s32 ok = 1;
        u32 weapon;

        hero->attacker = src;
        if (hero->local) {
            ok = 0;
        } else if (hero->hit_weapon == 5 && !(hit->flags & 0x80000)) {
            s32 carried = carried_by_vehicle(src);

            if (!hero->local && carried)
                ok = 0;
        }
        hero->attacker_team = -1;
        if (hero->hit_weapon == 4 && hero->attacker != 0 && hero->attacker->classId == 0x108C) {
            Owner *owner;

            team = hero->attacker->team;
            owner = guber_find_by_id(hero->attacker_uid);
            if (owner != 0 && !((owner->mask & object_id_type_mask) >> object_id_type_shift) && owner->local)
                hero->attacker_team = team;
        }
        weapon = hero->hit_weapon;
        if (weapon < 0x14) {
            u32 kind = weapon_get_stat_column(weapon);
            if (kind < 9)
                match_stats.count[hero->index][kind]++;
        }
        hero->reveal_timer = 0xB4;

        if (hit != 0 && (hit->flags & 0x80)) {
            WeaponData data = *omega_mod_def_get(7);
            s32 time;

            time = hero->poison_timer;
            if (time < data.f26 + 0x12)
                time = data.f26 + 0x12;
            hero->poison_timer = time;
            hero->poison_source = root_of(hit->source);
            hero->poison_weapon = hero->hit_weapon;
        }
        if (hit != 0 && (hit->flags & 0x20000)) {
            hero->spark_timer = hero->spark_timer < 0x3C ? 0x3C : hero->spark_timer;
        }
        if (hit != 0 && (hit->flags & 0x800000)) {
            hero->slow_timer = hero->slow_timer < 0x168 ? 0x168 : hero->slow_timer;
        }
        if (!forced && ok)
            return 0;
    }
    record = moby_get_damage_vars(hero->moby);
    if (hit != 0 && (hit->flags & 0x400) && hit->damage >= hero->health) {
        if (hero->local) {
            if (hero->seat_state == 0 || (hero->seat_state == 5 && hero->vehicle != 0 && hero->vehicle->kind == 2)) {
                hero->invulnerable_timer = 0x2F;
                switch (random_next_int() % 4) {
                case 0:
                    if (guber_event_find(hero, 5, 0) || guber_event_find(hero, 7, 0) || guber_event_find(hero, 8, 0)
                        || guber_event_find(hero, 9, 0))
                        goto done;
                    send_death(hero, 5);
                    break;
                case 1:
                    if (guber_event_find(hero, 5, 0) || guber_event_find(hero, 7, 0) || guber_event_find(hero, 8, 0)
                        || guber_event_find(hero, 9, 0))
                        goto done;
                    send_death(hero, 7);
                    break;
                case 2:
                    if (guber_event_find(hero, 5, 0) || guber_event_find(hero, 7, 0) || guber_event_find(hero, 8, 0)
                        || guber_event_find(hero, 9, 0))
                        goto done;
                    send_death(hero, 8);
                    break;
                case 3:
                    if (guber_event_find(hero, 5, 0) || guber_event_find(hero, 7, 0) || guber_event_find(hero, 8, 0)
                        || guber_event_find(hero, 9, 0))
                        goto done;
                    send_death(hero, 9);
                    break;
                }
            }
        }
    done:
        record->pad36[0x3C - 0x36] = 1;
        return 0;
    }
    if (!forced && overflow) {
        hero_take_damage(hero, hit->damage);
        hero->protected_damage = full_damage;
        return 0;
    }
    special = 0;
    if (hero->hit_weapon == 5)
        special = lacks(hit->flags, 0x80000);
    if (hero->type == 0xF) {
        hero->rail_pending_hit = hit;
        hero->rail_hit_pending = 1;
        return 0;
    }
    if (!apply)
        return 1;
    hero_stop_moby_loop_sounds(hero);
    light = 0;
    big = 0;
    held = 0;
    if (hit->flags2 & 1) {
        push = hit->pos.q;
        if (vu0_load_f(&hit->pos.f[3]) == 5627.9248f)
            big = 1;
    } else if (hit->source != 0) {
        push = vu0_sub_xyz(hero->pos, hit->source->pos);
    } else {
        push_back(hero, &push);
    }
    if (hero->state == 0x37)
        hero->moby->flags &= 0x7FFF;
    if (hero->state == 0x98 && !(hit->flags & 8)) {
        Hit *q = queued_hit(hero->moby, 1, 0);
        if (q != 0) {
            hero_take_damage(hero, q->damage);
            rumble_start_id(0x12, hero->pad2F00);
        }
        if (hero->health == 0.0f)
            hero->ops->set_state(hero, 0x16, 1, 0, 1);
        hero->invulnerable_timer = 0x2F;
        if (hero->hit_pause_timer == 0)
            hero->hit_pause_timer = 0x12;
        hero_play_sound(hero, 0x14, 0);
        return 0;
    }
    if (hero->type == 0x12) {
        Hit *q = queued_hit(hero->moby, 1, 1);
        if (!((hero->hit_weapon == 3 && (q == 0 || (s32)q->damage < 2))
              || (!hero->local && special && hero->state == 0x7D))) {
            hero->ops->set_state(hero, 0x74, 1, 0, 1);
        } else {
            light = 1;
            hero_take_damage(hero, q->damage);
            rumble_start_id(0x12, hero->pad2F00);
            hero->moby->hit = 0xFF;
        }
    } else if (hero->type == 0x11) {
        Hit *q = queued_hit(hero->moby, 1, 1);
        if (!((hero->hit_weapon == 3 && (q == 0 || (s32)q->damage < 2))
              || (!hero->local && special && hero->state == 0x7D))) {
            hero->ops->set_state(hero, 0x75, 1, 0, 1);
        } else {
            light = 1;
            hero_take_damage(hero, q->damage);
            rumble_start_id(0x12, hero->pad2F00);
            hero->moby->hit = 0xFF;
        }
    } else if (hit->flags & 8) {
        hero->ops->set_state(hero, 0x8E, 1, 0, 1);
        hero->input_lock_timer = 0xC8;
    } else {
        Hit *q = queued_hit(hero->moby, 1, 1);
        if (!((hero->hit_weapon == 3 && (q == 0 || (s32)q->damage < 2))
              || (!hero->local && special && hero->state == 0x7D))) {
            if ((hero->state != 0x37 && is_online_game == 1 && source != 0 && source->classId == 0x1095)
                || (source != 0 && source->classId == 0x23FA && 0.0f < (f32)hero->invulnerable_timer)
                || (hit->flags & 0x200)) {
                if (hero->state == 0x1D && hero->local)
                    camera_shake_in_range(0x1E, *hero->view_camera, 0, 0.5f, 1.0f, 1.0f);
                hero_take_damage(hero, q->damage);
                light = 1;
                hero->moby->hit = 0xFF;
                push = (vu0_q)0;
                if (!(hit->flags & 0x200)) {
                    hero->invulnerable_timer = 0x2F;
                    rumble_start_id(0x12, hero->pad2F00);
                } else {
                    rumble_start_id(3, hero->pad2F00);
                }
            } else if (hero->state != 0x91 && (f32)hero->invulnerable_timer <= 0.0f) {
                hero->ops->set_state(hero, 0x16, 1, 0, 1);
            } else {
                Moby *t;

                hero_take_damage(hero, q->damage);
                t = q->source;
                if (t != 0 && t->classId == 0x1095)
                    hero->invulnerable_timer = 0x2F;
                else
                    hero->invulnerable_timer = 0xA;
            }
        } else {
            light = 1;
            hero_take_damage(hero, q->damage);
            rumble_start_id(0x12, hero->pad2F00);
            hero->moby->hit = 0xFF;
        }
    }
    if (hero->state == 0x8E) {
        push = (vu0_q)0;
        held = 1;
    } else {
        f32 gravity = seconds_per_frame.rate;
        f32 side = gravity * 3.3f * hero->scale;
        f32 up = gravity * 1.7f * hero->scale;

        if (hero->b437)
            side = 0.0f;
        hero_shape_knockback(hero, &push, side, up, big);
        if (big && hit->type == 4 && hero->f2FB4 == 0)
            hero_scale_point_height(hero, &push, &push, 2.0f);
    }
    if (light)
        push = (vu0_q)0;
    if (is_online_game == 0) {
        hero->vel.q = push;
        hero->vel2.q = push;
        hero->vel.q = vector_limit_length(hero->vel.q, scaled(seconds_per_frame.rate, 3.3f, hero->scale));
        hero->vel2.q = vector_limit_length(hero->vel2.q, scaled(seconds_per_frame.rate, 3.3f, hero->scale));
    } else if (0.0f < hero->health) {
        hero->vel.q = vu0_add_xyz(hero->vel.q, push);
        hero->vel2.q = vu0_add_xyz(hero->vel2.q, push);
        if (!light) {
            hero->vel.q = vector_limit_length(hero->vel.q, scaled(seconds_per_frame.rate, 3.3f, hero->scale));
            hero->vel2.q = vector_limit_length(hero->vel2.q, scaled(seconds_per_frame.rate, 3.3f, hero->scale));
        }
    }
    if (hero->local && !special)
        hero->ops->f40(hero, &push, held, team, light);
    moby_flash_hit_tint(hero->moby, &hero->f2EBC);
    return 1;
}
