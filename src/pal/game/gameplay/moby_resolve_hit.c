/* cflags: -ffast-math -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct Moby Moby;
typedef struct Hit Hit;
typedef struct Vtbl Vtbl;

typedef struct {
    u8 f;
} Flag;

typedef struct {
    u8 pad00[0x14];
    Vtbl *vt;
} Handler;

struct Vtbl {
    u8 pad00[0x1C];
    s32 (*is_same_team)(Handler *, s32);
    s32 (*get_team)(Handler *);
};

struct Moby {
    u8 pad00[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[3];
    Moby *f24link;
    u8 pad28[4];
    u8 hit_slot;
    u8 pad2D[0xB8 - 0x2D];
    Moby *parent;
    s16 cls;
    u8 padBE[2];
    vu0_q fC0;
};

typedef struct {
    u8 pad00[0x46];
    u8 f46;
} MobyExt;

struct Hit {
    u8 pad00[0x10];
    vu0_q vec;
    Moby *attacker;
    s32 flags;
    u8 type;
    u8 reaction;
    u16 f2A;
    f32 damage;
    s32 f30;
};

typedef struct {
    f32 hp;
    s32 maxHp;
    u8 pad08[0x10];
    Moby *attacker;
    u8 pad1C[8];
    s16 f24;
    u8 pad26[4];
    s16 f2A;
    u16 f2C;
    s16 team;
    u8 pad30[0xD];
    u8 f3D;
    u8 f3E;
    u8 pad3F[4];
    s8 kill_credit_record;
    u8 tracks_kill_credit;
    u8 pad45;
    u8 weapon_slot;
    u8 pad47[0x31];
    s32 damage_mask;
    u8 pad7C[4];
    f32 f80;
    f32 f84;
    f32 f88;
    f32 damage_threshold;
} Health;

typedef struct {
    u8 pad00[4];
    s32 f4;
    void *f8;
    f32 fC;
    u8 pad10[1];
    u8 f11;
    u8 pad12[1];
    u8 f13;
    u8 pad14[4];
    s8 f18;
    u8 pad19[0xF];
    f32 f28;
    u8 pad2C[4];
    s32 f30;
    u8 pad34[8];
    f32 f3C;
    f32 same_class_damage_scale;
    u8 pad44[4];
    s32 f48;
    u8 pad4C[0x10];
    u16 f5C;
    u8 pad5E[2];
    u16 f60;
    u16 f62;
    u16 f64;
    u16 f66;
    u16 f68;
    u16 f6A;
    u16 f6C;
    u16 f6E;
} State;

typedef struct {
    s32 flags;
    u8 pad04[0x2C];
    u8 f30;
    u8 pad31[0x2B];
    Moby *f5C;
    u8 pad60[0x1C];
    f32 f7C;
    u8 pad80[0x64];
    f32 fE4;
    s32 fE8;
    u8 padEC[4];
    s32 fF0;
    u8 padF4[4];
    f32 fF8;
} Mover;

typedef struct {
    u8 pad00[0xA0];
    vu0_q pos;
    u8 padB0[0x2318 - 0xB0];
    s32 weapon;
    u8 pad231C[0x26E4 - 0x231C];
    u8 *inventory;
    u8 pad26E8[0x2EF0 - 0x26E8];
    Moby *moby;
} Player;

typedef struct {
    u8 pad00[0xA0];
    vu0_q position;
    u8 pad[0x2318 - 0xB0];
    s32 weapon;
} PlayerMain;

typedef struct {
    u8 pad00[0x3C];
    Moby *moby;
} Slot;

typedef struct {
    u8 pad00[8];
    f32 damage_scale;
    u8 pad0C[0x18];
} Entry468;

typedef struct {
    s16 pad00[0x13];
    s16 time;
    f32 f28;
    f32 ratio;
    u8 pad30[8];
} Record;

typedef struct {
    u8 pad00[0x1C];
    u16 f1C;
    s16 f1E;
} Target;

typedef struct {
    void *(*spawn)(Moby *, s32, s32);
    void (*update)(void *, s32);
} SpawnHook;

typedef struct {
    u8 pad00[0x1C];
    void (*f1C)(s32);
} DeathHook;

extern s32 game_frame_count;
extern s32 game_difficulty;
extern s32 is_online_game[1];
extern PlayerMain *D_0021EE38;
f32 D_0021F380 = 2.0f;
extern s32 D_0021F384;
extern Slot damage_queue[];
extern Player *hero_list[];
extern Entry468 D_L01_003BD588[];

extern Health *moby_get_damage_vars_pal(void *);
extern State *moby_get_reaction_vars(void *);
extern Mover *moby_get_motion_vars_pal(void *);
extern Hit *moby_damage_get(Moby *, s32, s32);
extern s32 timer_tick_short(s16 *);
extern Handler *moby_resolve_from_parents(void *);
extern s32 func_0053E038(void *);
extern s32 text_id_remap_pal(s32);
extern Target *moby_pvar_header_word0c(void *);
extern s16 moby_get_target_flags(void *);
extern s32 func_00511D80(void *);
extern s32 damage_unknown_weapon_slot(void *);
extern s32 moby_get_weapon_slot(void *, s32);
extern s32 kill_credit_add(void *, s32, f32, s32);
extern s32 sound_play_class_at(s32, s32, void *, void *, s32);
extern Record *omega_mod_def_get(s32);
extern s32 weapon_get_omega_mod(u8 *, s32);
extern s16 weapon_get_level_pal(u8 *, s32);
extern void *class_vtable_get_pal(s32, s32, s32);
extern void moby_release_attack_slot(void *);
extern f32 moby_get_time_scale(void *);
extern void moby_set_tint(void *, s32, s32, s32);
extern s32 moby_set_time_scale(void *, f32, s32);
extern void sound_stop_moby_voices(void *, s32);
extern void moby_scatter_surface_pieces(void *);
extern void vehicle_spawn_from_wreck(void *, s32, s32);
extern void hero_credit_kill(void *, s32);
extern f32 moby_local_xy_length(void *, vu0_q, void *);
extern vu0_q moby_flatten_direction_to_length(void *, vu0_q, void *, f32);

#define MAX(a, b) ((a) < (b) ? (b) : (a))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

static __inline__ Moby *getRoot(Moby *m) {
    Moby *p1, *p2, *p3, *p4, *p5, *p6, *p7, *p8;

    return ((p1 = m->parent) != NULL) ?
           (((p2 = p1->parent) != NULL) ?
            (((p3 = p2->parent) != NULL) ?
             (((p4 = p3->parent) != NULL) ?
              (((p5 = p4->parent) != NULL) ?
               (((p6 = p5->parent) != NULL) ?
                (((p7 = p6->parent) != NULL) ?
                 (((p8 = p7->parent) == NULL) ? p7 : p8)
                : p6)
               : p5)
              : p4)
             : p3)
            : p2)
           : p1)
          : m;
}

static __inline__ Slot *slotOf(s32 i) {
    return damage_queue + i;
}

static __inline__ Hit *getHit(Moby *m, s32 mask) {
    if (m->hit_slot == 0xFF || slotOf(m->hit_slot)->moby != m) {
        return 0;
    }
    return moby_damage_get(m, mask, 0);
}

static __inline__ s32 isBelow(Moby *m, Mover *mover, f32 height) {
    s32 below = 0;

    if (vu0_lane_z(m->pos) < height) {
        below = 1;
    } else if (mover->f30 != 0 && mover->fE4 < height && 0.0f < mover->f7C &&
               vu0_lane_z(m->pos) < vu0_lane_z(D_0021EE38->position) - 10.0f) {
        below = 1;
    }
    return (u8)below;
}

static __inline__ s32 isFire(Hit *hit) {
    Flag fire;

    fire.f = hit != 0 ? (hit->flags & 0x20) != 0 : 0;
    return fire.f;
}

static __inline__ f32 ratio(f32 a, f32 b) {
    return a / b;
}

static __inline__ Player *findPlayer(Moby *m, s32 kind) {
    s32 i;
    Player *p;

    for (i = 0, p = hero_list[0]; i < 10; p = hero_list[++i]) {
        if (p != 0 && p->moby == m) {
            break;
        }
    }
    if (p != 0 && weapon_get_omega_mod(p->inventory, p->weapon) != kind) {
        p = 0;
    }
    return p;
}

/* Resolves the pending hit on a moby: outputs the damage, the damage blocked as friendly fire,
   the hit direction and the reaction, and starts the status effects the hit flags ask for. */
void moby_resolve_hit(Moby *moby, f32 *damage, f32 *friendly_damage, vu0_q *hit_direction, u8 *reaction, Hit *hit) {
    Record rec;
    Health *health;
    State *state;
    Mover *mover;
    Moby *root;
    Moby *attackRoot;
    s32 sameTeam;

    health = moby_get_damage_vars_pal(moby);
    state = moby_get_reaction_vars(moby);
    mover = moby_get_motion_vars_pal(moby);
    *damage = 0.0f;
    *friendly_damage = 0.0f;
    *reaction = 0;
    qzero_r(hit_direction);
    if (health != 0) {
        if (health->hp <= 0.0f) {
            return;
        }
        if (health->attacker != 0) {
            if (health->attacker->state == 0xFE || (health->attacker != 0 && health->attacker->state == 0xFD)) {
                health->attacker = 0;
                health->f24 = 0;
            }
        }
        if (health->f24 > 0) {
            if (health->f24++ >= 0x65) {
                health->attacker = 0;
                health->f24 = 0;
            }
        }
        if (health->f3E != 0) {
            health->f3E--;
        }
    }
    if (hit == 0) {
        hit = getHit(moby, health->damage_mask);
        moby->hit_slot = 0xFF;
        if (mover != 0 && mover->f5C != 0) {
            Hit *other = getHit(mover->f5C, health->damage_mask);

            mover->f5C->hit_slot = 0xFF;
            if (other != 0 && (hit == 0 || hit->damage < other->damage)) {
                hit = other;
            }
        }
    }
    if (health != 0 && !timer_tick_short(&health->f2A) && hit != 0 && hit->damage <= health->damage_threshold) {
        hit = 0;
    }
    if (mover != 0 && health != 0 && state != 0) {
        if ((mover->fF0 != 0 || 0.0f < mover->fF8) && state->f11 != 0 && state->f30 != 0 && mover->fE8 >= 0 &&
            ((state->f30 >> mover->fE8) & 1)) {
            hit = 0;
            *damage = health->maxHp;
        }
        if (isBelow(moby, mover, state->f28)) {
            hit = 0;
            *damage = health->maxHp;
        }
    }
    if (hit != 0) {
        *damage = hit->damage;
        *reaction = hit->reaction;
        if (hit->type == 10) {
            *damage = 0.0f;
        } else if (health != 0 && health->f2A != 0) {
            *damage = hit->damage - health->damage_threshold;
        }
        if (hit->flags & 0x200) {
            *reaction = 0;
        }
        if (hit->attacker != 0) {
            s32 yes = 1;

            sameTeam = 0;
            root = getRoot(moby);
            attackRoot = getRoot(hit->attacker);
            if (is_online_game[0] == yes) {
                Handler *mine = moby_resolve_from_parents(moby);
                s32 team = 10;
                Handler *theirs = moby_resolve_from_parents(hit->attacker);

                if (mine != 0) {
                    team = mine->vt->get_team(mine);
                } else {
                    Health *h = moby_get_damage_vars_pal(root);

                    if (h != 0) {
                        team = h->team;
                    }
                }
                if (theirs != 0) {
                    sameTeam = theirs->vt->is_same_team(theirs, team);
                } else {
                    s32 other = 10;
                    s32 same;
                    Health *h = moby_get_damage_vars_pal(getRoot(hit->attacker));

                    if (h != 0) {
                        other = h->team;
                    }
                    same = 0;
                    if (other != 10) {
                        same = other == team;
                    }
                    sameTeam = same;
                }
            } else {
                Health *a = moby_get_damage_vars_pal(root);
                Health *b = moby_get_damage_vars_pal(attackRoot);

                if (a != 0 && b != 0) {
                    s32 flagA = (a->f2C & 7) != 0;
                    s32 flagB = (b->f2C & 7) != 0;

                    if (attackRoot->cls == 0x243C && func_0053E038(moby)) {
                        flagB = 0;
                    }
                    if (flagA && flagB) {
                        sameTeam = yes;
                        if (a->team != b->team) {
                            sameTeam = 0;
                        }
                    }
                }
            }
            if (attackRoot->cls == 0x268B) {
                s32 cls = text_id_remap_pal(root->cls);

                if (cls == 0x2051 || cls == 0x99C || cls == 0x23FF) {
                    *damage = 1000.0f;
                }
            }
            if (sameTeam) {
                *friendly_damage = *damage;
                *damage = 0.0f;
                *reaction = 0;
            } else {
                Target *t = moby_pvar_header_word0c(attackRoot);

                if (t != 0 && (t->f1C & 0x1000) && !(moby_get_target_flags(moby) & 7)) {
                    *damage += *damage;
                }
            }
            if (state != 0) {
                if (game_frame_count - state->f4 < 0x65 ||
                    (!func_00511D80(attackRoot) && attackRoot->cls != 0x268B && game_frame_count - state->f4 < 0xFB &&
                     *damage < health->hp)) {
                    *reaction = 0;
                }
            }
            if (health != 0) {
                if (health->attacker != hit->attacker) {
                    health->attacker = hit->attacker;
                    if (is_online_game[0] == 1) {
                        health->weapon_slot = damage_unknown_weapon_slot(hit->attacker);
                    } else {
                        health->weapon_slot = moby_get_weapon_slot(hit->attacker, 0);
                    }
                    health->f24 = 1;
                } else if (hit->type == 9) {
                    if (health->f24 < 0x32) {
                        *damage = 0.0f;
                    } else {
                        health->f24 = 1;
                    }
                } else {
                    if (health->f24 < 8) {
                        *damage = 0.0f;
                    } else {
                        health->f24 = yes;
                    }
                }
                if (health->tracks_kill_credit != 0) {
                    if ((attackRoot != 0 && attackRoot->cls == 0x268B) || health->weapon_slot == 0xC8) {
                        health->kill_credit_record = kill_credit_add(moby, D_0021EE38->weapon, *damage, health->kill_credit_record);
                    } else if (health->weapon_slot < 0x14) {
                        health->kill_credit_record = kill_credit_add(moby, health->weapon_slot, *damage, health->kill_credit_record);
                    }
                }
            }
        }
        if (moby->f24link != 0 && ((MobyExt *)moby->f24link)->f46 == 5) {
            *damage *= D_L01_003BD588[game_difficulty].damage_scale;
        }
        if (state != 0) {
            if (state->same_class_damage_scale != 0.0f && hit->attacker != 0 && moby->cls == hit->attacker->cls) {
                *damage *= state->same_class_damage_scale;
            }
        }
        if (state != 0) {
            s32 cut;

            if (state->f13 != 0) {
                *damage *= state->f3C;
            }
            cut = *reaction;
            if (state->f18 < cut) {
                cut = state->f18;
            }
            *reaction -= cut;
        }
        if (hit->f30 & 1) {
            *hit_direction = hit->vec;
        } else {
            vu0_q flat = vu0_scale_xyz(moby->fC0, vu0_const_x(0xBF800000));

            *hit_direction = flat;
            *hit_direction = vu0_set_zw(flat, vu0_pack(vu0_pair_const(0, 0), vu0_pair_const(0x3F800000, 0x45AFDF66)));
        }
        if (moby->cls == 0x20B5 && hit->attacker != 0 && hit->attacker->cls == 0x268B) {
            *damage *= 0.5f;
        }
        if ((0.0f < *damage || (0.0f < *friendly_damage && (hit->flags & 0x20000))) && state != 0 &&
            !(mover != 0 && (mover->flags & 0x8000))) {
            hit->flags |= D_0021F384;
            hit->flags &= health->damage_mask;
            if (hit->flags & 0x20) {
                state->f5C |= 0x10;
                state->f68 = MAX(state->f68, 5);
            }
            if (hit->flags & 0x8000) {
                state->f5C |= 2;
                rec = *omega_mod_def_get(1);
                state->f62 = MAX(state->f62, (rec.time * 5 + 2) / 6);
            }
            if ((hit->flags & 0x40) && state->f64 == 0) {
                f32 knock;
                s32 one = 1;

                state->f5C |= 0x84;
                state->f64 = 0x96;
                state->f6E = MAX(state->f6E, 0x11);
                if (is_online_game[0] == one) {
                    sound_play_class_at(0x40, 0, moby, 0, 0x251C);
                } else {
                    sound_play_class_at(0x2D, 0, moby, 0, 0x23F7);
                }
                knock = D_0021F380;
                if (hit->attacker != 0) {
                    Moby *m = getRoot(hit->attacker);

                    if (func_00511D80(m)) {
                        Player *p = findPlayer(m, 8);

                        if (p != 0) {
                            knock = (f32)weapon_get_level_pal(p->inventory, p->weapon) * 2.0f;
                            knock = MAX(MIN(knock, 20.0f), 1.0f);
                        }
                    }
                }
                D_0021F380 = knock;
            }
            if ((hit->flags & 0x80) &&
                (mover != 0 || moby->cls == 0x2722 || moby->cls == 0x2730 || moby->cls == 0x2008 || moby->cls == 0x2608 ||
                 class_vtable_get_pal(moby->cls, 6, 0xD0) != 0)) {
                state->f5C |= 0x20;
                rec = *omega_mod_def_get(7);
                state->f6A = MAX(state->f6A, ((rec.time + 0x12) * 5 + 2) / 6);
                state->fC = 12.0f;
                if (hit->attacker != 0) {
                    Moby *m = getRoot(hit->attacker);

                    if (func_00511D80(m)) {
                        Player *p = findPlayer(m, 7);

                        if (p != 0) {
                            s32 level = weapon_get_level_pal(p->inventory, p->weapon);

                            if (level < 10) {
                                f32 v = (f32)(level + 1);

                                state->fC = ratio((v + v) * (f32)rec.time, 60.0f);
                            } else {
                                state->fC = ratio(((f32)(level - 9) * 0.222222f + 20.0f) * (f32)rec.time, 60.0f);
                            }
                        }
                    }
                }
            }
            if ((hit->flags & 0x100) && mover != 0) {
                u8 full;

                rec = *omega_mod_def_get(6);
                health->f88 += *damage;
                full = 0;
                if ((f32)health->maxHp * rec.ratio <= health->f88) {
                    full = 1;
                }
                if (full) {
                    Target *t;
                    SpawnHook *hook;

                    state->f5C |= 0x40;
                    state->f6C = MAX(state->f6C, (rec.time * 5 + 2) / 6);
                    t = moby_pvar_header_word0c(moby);
                    if (t != 0) {
                        t->f1C |= 0x1000;
                        if (t->f1E <= 0) {
                            moby_release_attack_slot(moby);
                        }
                    }
                    hook = class_vtable_get_pal(0x26A9, 0, 8);
                    if (hook != 0) {
                        if (state->f8 == 0) {
                            Moby *obj = moby;

                            if (mover != 0 && mover->f5C != 0) {
                                obj = mover->f5C;
                            }
                            state->f8 = hook->spawn(obj, state->f6C, health->f3D);
                        } else {
                            hook->update(state->f8, state->f6C);
                        }
                    }
                }
            }
            if (hit->flags & 0x2000000) {
                state->f5C |= 0x100;
            }
            if (hit->flags & 0x10000) {
                state->f5C |= 8;
                state->f66 = MAX(state->f66, 0x32);
            }
            if (hit->flags & 0x20000) {
                state->f5C |= 4;
                rec = *omega_mod_def_get(2);
                state->f64 = MAX(state->f64, (rec.time * 5 + 2) / 6);
            }
            if ((hit->flags & 0x800000) && mover != 0) {
                f32 zero;
                s32 alive;
                s32 burst;

                state->f5C |= 1;
                zero = 0.0f;
                alive = 1;
                rec = *omega_mod_def_get(3);
                state->f60 = MAX(state->f60, (rec.time * 5 + 2) / 6);
                health->f84 += *damage;
                if (!(moby_get_time_scale(moby) == zero)) {
                    alive = 0;
                }
                burst = 0;
                if ((f32)health->maxHp * rec.ratio <= health->f84) {
                    burst = state->f48 != 6;
                }
                moby_set_tint(moby, 5, 0x80804000, 0);
                if (burst) {
                    moby_set_time_scale(moby, zero, state->f60);
                    sound_stop_moby_voices(moby, 0);
                    if (!alive) {
                        moby_scatter_surface_pieces(moby);
                    }
                } else {
                    moby_set_time_scale(moby, rec.f28, state->f60);
                }
            }
            if ((hit->flags & 0x400) && health != 0) {
                if (mover != 0 && state != 0 && state->f48 != 6) {
                    health->f80 += *damage;
                    rec = *omega_mod_def_get(5);
                    if ((f32)health->maxHp * rec.ratio <= health->f80) {
                        DeathHook *death;

                        health->hp = MAX(health->hp - *damage, 0.1f);
                        health->f80 = 0.0f;
                        *damage = 0.0f;
                        sound_stop_moby_voices(moby, 0);
                        vehicle_spawn_from_wreck(moby, rec.time, -1);
                        death = class_vtable_get_pal(0x2682, 0, 0x28);
                        if (death != 0 && death->f1C != 0) {
                            death->f1C(moby->cls);
                        }
                        hero_credit_kill(moby, 0);
                    }
                }
            }
        }
    }
    if (health != 0) {
        if (health->hp <= 1.0f && 0.0f < *damage) {
            *damage = MAX(*damage, 1.0f);
        }
    }
    if (health != 0) {
        if (hit != 0 && (hit->flags & 0x10)) {
            Moby *att;

            health->f3E = 8;
            att = hit->attacker;
            if ((att != 0 && att->state != 0xFE && att->state != 0xFD && att->cls == 0x10A9) || hit->f2A == 0x10A9) {
                health->f2A = 0x4B;
            }
        }
    }
    if (health != 0) {
        if (state != 0 && 0.0f < *damage && health->weapon_slot < 0x14 && health->weapon_slot == 1) {
            f32 len = moby_local_xy_length(moby, *hit_direction, 0);
            vu0_q d = vu0_sub_xyz(moby->pos, hero_list[0]->pos);

            *hit_direction = d;
            *hit_direction = moby_flatten_direction_to_length(moby, d, 0, len);
        }
    }
    if (health != 0) {
        if (hit != 0) {
            health->damage_threshold = hit->damage;
        }
    }
    if (*damage >= health->hp) {
        hero_credit_kill(moby, isFire(hit));
    }
}
