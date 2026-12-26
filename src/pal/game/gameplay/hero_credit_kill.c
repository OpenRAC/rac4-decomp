#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct MobyLink {
    u8 pad0[0xB8];
    struct MobyLink *parent;
    s16 class_id;
} MobyLink;

typedef struct {
    u8 pad0[0x18];
    MobyLink *source;
    u8 pad1C[0x46 - 0x1C];
    u8 weapon_slot;
} DamageRecord;

typedef struct {
    u8 pad0[0x2318];
    s32 weapon;
    u8 pad231C[0x26E4 - 0x231C];
    u8 *inventory;
    u8 pad26E8[0x2F10 - 0x26E8];
    s32 player_index;
} Hero;

typedef struct {
    u8 pad0[4];
    void (*on_hero_kill)(void *, Hero *, s32, s32, s32, s32);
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
    s32 weapon_kills[(0x1F4 - 0x14) / 4];
    s32 category_kills[(0x24C - 0x1F4) / 4];
    s32 f24C[4];
    s32 f25C[4];
    s32 f26C;
    u8 pad270[0x2A0 - 0x270];
} HeroStats;

typedef struct {
    s32 pad0[3];
    s32 kills[26];
} MissionStats;

extern HeroStats hero_stats[];
extern MissionStats mission_stats;
extern Hero *hero_list[];
extern s32 is_online_game;
extern s32 D_0021EE58;

extern void *moby_get_damage_vars(void *object);
extern s32 moby_get_reaction_vars(void *o);
extern s32 mp_player_from_moby_ntsc(s32 arg0);
extern void *class_vtable_get(s32 object_class, s32 selector, s32 unused);
extern s32 rand_below(s32 a0);
extern s16 weapon_get_omega_mod(u8 *a0, s32 a1);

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

static inline void count_weapon(Hero *pl, s32 kind) {
    s32 idx = pl->player_index;

    if (idx < 2) {
        hero_stats[idx].weapon_kills[kind]++;
    }
}

static inline void count_team(void) {
    s32 idx = (is_online_game == 0 && D_0021EE58 == 1) ? rand_below(2) : 0;

    mission_stats.kills[idx]++;
}

static inline void count_class(Hero *pl, s32 kind) {
    s32 idx = pl->player_index;

    if (idx < 2) {
        hero_stats[idx].category_kills[kind]++;
    }
}

static inline void count_special(Hero *pl, s32 kind) {
    s32 idx = pl->player_index;

    if (idx < 2) {
        hero_stats[idx].f24C[kind]++;
        hero_stats[idx].f26C++;
    }
}

static inline void count_bonus(Hero *pl, s32 kind) {
    s32 idx = pl->player_index;

    if (idx < 2) {
        hero_stats[idx].f25C[kind]++;
        hero_stats[idx].f26C++;
    }
}

/* Credits the destruction of a moby: when the root of the damage source is a hero (class
   0x23F7), notifies handler 0x2682 and bumps that player's kill, category and total counters;
   class 0x268B calls the handler's second method; otherwise the f6A and f6E flags credit the
   first hero holding weapon category 7 or 8, and anything else counts for player 0 or a random
   one of two. */
void hero_credit_kill(void *moby, s32 flag) {
    DamageRecord *damage;
    Info *damage_info;
    Hero *hero;
    Handler *h;
    s32 weapon;
    s32 i;
    Hero **cursor;
    Hero *other;

    damage = moby_get_damage_vars(moby);
    damage_info = (Info *)moby_get_reaction_vars(moby);
    if (damage == 0) {
        return;
    }

    if (damage->source != 0 && TOP(damage->source) != NULL && TOP(damage->source)->class_id == 0x23F7) {
        hero = (Hero *)mp_player_from_moby_ntsc((s32)TOP(damage->source));
        if (hero != 0) {
            h = class_vtable_get(0x2682, 0, 0x28);
            if (damage->weapon_slot == 0 || damage->weapon_slot == 0xFF) {
                if (damage->source->class_id == 0x2052) {
                    if (h != 0 && h->on_hero_kill != 0) {
                        h->on_hero_kill(moby, hero, 0, 1, 0, 0);
                    }
                    count_special(hero, 0);
                }
                if (damage->source->class_id == 0x253F) {
                    if (h != 0 && h->on_hero_kill != 0) {
                        h->on_hero_kill(moby, hero, 0, 0, 1, 0);
                    }
                    count_special(hero, 3);
                }
                if (damage->source->class_id == 0x2064 && flag != 0) {
                    if (h != 0 && h->on_hero_kill != 0) {
                        h->on_hero_kill(moby, hero, 0, 0, 0, 1);
                    }
                    count_special(hero, 1);
                    count_bonus(hero, 1);
                }
                if (damage->source->class_id == 0x23FA) {
                    s32 slot = 1;

                    if (h != 0 && h->on_hero_kill != 0) {
                        h->on_hero_kill(moby, hero, slot, 0, 0, 0);
                    }
                    count_weapon(hero, slot);
                }
            } else {
                weapon = damage->weapon_slot;
                if (damage->source->class_id == 0x1B35 && weapon == 0xC8) {
                    weapon = hero->weapon;
                }
                if (h != 0 && h->on_hero_kill != 0) {
                    h->on_hero_kill(moby, hero, weapon, 0, 0, 0);
                }
                count_weapon(hero, weapon);
                if (weapon_get_omega_mod(hero->inventory, weapon) != 0) {
                    count_class(hero, weapon_get_omega_mod(hero->inventory, weapon));
                }
            }
            mission_stats.kills[hero->player_index]++;
        } else {
            count_team();
        }
        return;
    } else if (damage->source != 0 && TOP(damage->source) != NULL && TOP(damage->source)->class_id == 0x268B) {
        Handler *g = class_vtable_get(0x2682, 0, 0x28);

        if (g != 0 && g->f10 != 0) {
            g->f10();
        }
        mission_stats.kills[0]++;
        return;
    } else if (damage_info != 0) {
        if (damage_info->f6A != 0) {
            cursor = hero_list;
            other = *cursor;
            for (i = 0; i < 10; i++) {
                if (other != 0 && weapon_get_omega_mod(other->inventory, other->weapon) == 7) {
                    Handler *g = class_vtable_get(0x2682, 0, 0x28);

                    if (g != 0 && g->on_hero_kill != 0) {
                        g->on_hero_kill(moby, other, other->weapon, 0, 0, 0);
                    }
                    mission_stats.kills[other->player_index]++;
                    return;
                }
                cursor++;
                other = *cursor;
            }
            return;
        }
        if (damage_info->f6E != 0) {
            cursor = hero_list;
            other = *cursor;
            for (i = 0; i < 10; i++) {
                if (other != 0 && weapon_get_omega_mod(other->inventory, other->weapon) == 8) {
                    Handler *g = class_vtable_get(0x2682, 0, 0x28);

                    if (g != 0 && g->on_hero_kill != 0) {
                        g->on_hero_kill(moby, other, other->weapon, 0, 0, 0);
                    }
                    mission_stats.kills[other->player_index]++;
                    return;
                }
                cursor++;
                other = *cursor;
            }
            return;
        }
    }
    count_team();
}
