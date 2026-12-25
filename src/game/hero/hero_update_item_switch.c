/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct Hero Hero;
typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x1C];
    s32 (*same_team)(Hero *, s32); /* the same team */
    u8 pad20[0x1C];
    s32 (*set_state)(Hero *, s32, s32, s32, s32); /* sets the state */
    u8 pad40[0xC];
    s32 (*player_index)(Hero *); /* the player's index */
} HeroOps;

typedef struct {
    u8 pad0[0x12];
    u8 f12;
    u8 pad13[0x2D1];
    u8 f2E4; /* team */
} MobyVars;

typedef struct {
    u8 pad0[0xC];
    u8 fC; /* animations */
} MobyClass;

struct Moby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 state; /* state */
    u8 pad21[3];
    MobyClass *moby_class;
    Moby *next; /* next */
    u8 pad2C[0x80];
    MobyVars *pvars;
    u8 padB0[0xC];
    s16 class_id; /* class */
};

typedef struct {
    u8 pad0[0x1A4];
    s32 pressed; /* buttons pressed */
} Pad;

/* What the hero holds in one place. */
typedef struct {
    Moby *moby;
    Moby *f4;
    u8 pad8[0x11];
    u8 f19;
    u8 f1A;
    u8 pad1B;
    u8 f1C; /* state */
    u8 f1D;
    u8 pad1E[2];
    s32 f20;
    s32 f24;
    s32 item; /* item */
    u8 pad2C[0x24];
} Slot;

typedef struct {
    s32 requested[6];        /* the items asked for */
    s32 wanted[6];           /* the items to hold */
    s32 previous[6];         /* the items held before */
    s32 restore_previous[6]; /* go back to the item held before */
    s32 loading_item;        /* the item whose class is being loaded */
    s32 f64;
} Equip;

struct Hero {
    u8 pad0[0x14];
    HeroOps *ops;
    u8 pad18[0x88];
    vu0_q pos;
    u8 padB0[0x2C0];
    s32 f370;
    u8 pad374[0x44];
    s16 f3B8;
    u8 pad3BA[0x236];
    s32 f5F0;
    s16 f5F4;
    u8 pad5F6[0x127A];
    s32 f1870;
    u8 pad1874[0x1DC];
    u16 f1A50;
    u8 pad1A52[0x3E];
    f32 f1A90;
    u8 pad1A94[0x85C];
    Slot slots[4];
    u8 pad2430[0x80];
    s32 chosen_items[5]; /* the items chosen */
    u8 pad24C4[0x108];
    s32 state; /* state */
    u8 pad25D0[4];
    s32 f25D4;
    u8 pad25D8[0x82];
    u8 f265A;
    u8 pad265B[9];
    u8 f2664;
    u8 pad2665;
    u8 f2666;
    u8 pad2667[4];
    u8 f266B;
    u8 f266C;
    u8 local; /* played at this console */
    u8 pad266E[6];
    Equip equip;
    u8 pad26DC[8];
    s32 inventory;
    u8 pad26E8[0x600];
    f32 f2CE8;
    u8 pad2CEC[4];
    vu0_q f2CF0;
    u8 pad2D00[0x120];
    f32 health; /* health */
    u8 pad2E24[0xAF];
    u8 f2ED3;
    u8 pad2ED4[0xC];
    s32 f2EE0;
    u8 pad2EE4[4];
    s32 f2EE8;
    u8 pad2EEC[8];
    s32 f2EF4;
    u8 pad2EF8[8];
    Pad *pad;
    u8 pad2F04[0xC];
    s32 player; /* player */
    u8 pad2F14[0xB0];
    u8 f2FC4;
};

typedef struct {
    u8 pad0[0x20];
    s16 f20; /* class */
    u8 pad22[0x1E];
    s16 f40;
} Item;

typedef struct {
    u8 pad0[0xA8];
    u8 fA8[4];
} Options;

typedef struct {
    u8 pad0[0x27];
    u8 f27[4];
} Totals;

extern Options D_00171D38;
extern Totals D_00171B40;
extern s32 current_level;
extern s32 is_online_game;
extern s32 current_challenge_index;
extern u8 D_00220BAC;
extern Moby *D_00221414;
extern s32 D_00241B00[];

extern void func_00439B00(u32, s32);
extern s32 func_00439D28(s32);
extern s32 func_00453568(u8 *);
extern void moby_delete(s32);
extern s32 rand_int(s32, s32);
extern void moby_set_anim(Moby *, s32, s32, f32);
extern s32 func_0048F878(s32, s32, s32 *, Pad *);
extern void func_00496BD0(s32, s32);
extern void func_00496D40(s32, s32, s32);
extern void func_00496D60(s32, s32);
extern void func_00496D80(s32);
extern void func_00496EE8(void);
extern s32 func_004A7C08(s32);
extern s32 func_004A7DB0(s32);
extern void func_004E1A58(Moby *, s32);
extern Hero *func_00510C00(void);
extern void func_00514A58(Hero *);
extern s32 auto_aim_find_target(Hero *, f32, f32, vu0_q *, f32, f32, s32, s32);
extern void func_005168E0(Hero *);
extern Item *weapon_def_get(s32, s32);
extern s32 func_00548DA0(s32, s32);

/* The distance between two points on the ground plane. */
static __inline__ f32 distance_xy(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q way = vu0_sub_xyz(a, b);

    way = vu0_mul(way, way);
    way = vu0_sum_xy(way);
    return vu0_read_x(vu0_sqrt(way, saved));
}

/* The ground-plane distance from a moby to the hero, or to the hero returned by func_00510C00
   when none is given. */
static __inline__ f32 distance_to(Hero *hero, Moby *moby) {
    if (hero == 0) {
        hero = func_00510C00();
    }
    return distance_xy(moby->pos, hero->pos);
}

/* The address of a slot's entry in a per-slot list. */
static __inline__ s32 *at(s32 *entries, s32 slot) {
    return entries + slot;
}

/* Takes up the item that the player or the game asks for in one of the hero's places: the wrench and the other fixed
 * items by the buttons and the rules of the match, the item held before, or the one requested. Once its class is
 * loaded the change begins: the old item is put away and the hero's reach is set for the new one. */
void hero_update_item_switch(Hero *hero, s32 slot) {
    s32 previous_choice = hero->chosen_items[slot];
    s32 changed;
    s32 was_requested;
    s32 allowed;

    if ((current_level == 1 || current_level == 0x15) && current_challenge_index < 8 && D_00241B00[0] == 0 && slot == 0 &&
        hero->slots[0].item == 1) {
        return;
    }
    if (slot == 0 && hero->f2666 != 0 && hero->slots[0].item != 1) {
        hero->f266B = 1;
        hero->f266C = 0;
    }
    if (hero->local != 0 && slot == 0 && hero->slots[0].item == 1 && hero->equip.previous[0] == 0) {
        if (func_004A7DB0(hero->ops->player_index(hero)) != 0) {
            hero->chosen_items[0] = func_004A7DB0(hero->ops->player_index(hero));
        }
    }
    if (hero->f2664 != 0 && slot == 0 && (hero->f266B == 0 || hero->slots[0].item == 1)) {
        hero->f266B = 0;
        return;
    }
    changed = 0;
    allowed = 1;
    if (is_online_game == 1 && func_00548DA0(hero->inventory, 0xD) != 0) {
        if (D_00220BAC != 0) {
            if (func_0048F878(0x80, 3, 0, hero->pad) != 0 && slot == 0 && hero->slots[0].item != 0xD) {
                Moby *moby;
                s32 near = 0;

                for (moby = D_00221414; moby != 0; moby = moby->next) {
                    if (moby->class_id == 0x2075 && (moby->pvars->f2E4 == 0xA || hero->ops->same_team(hero, moby->pvars->f2E4) == 0)) {
                        if (distance_to(hero, moby) <= 8.0f) {
                            near = 1;
                        }
                    }
                }
                if (near != 0) {
                    hero->equip.wanted[slot] = 0xD;
                    if (hero->local != 0) {
                        func_00496D40(hero->ops->player_index(hero), 0xD, 0);
                    }
                    changed = 1;
                    if (hero->state == 0x91) {
                        hero->ops->set_state(hero, 0, 1, 0, 1);
                    }
                    allowed = 0;
                }
            }
        } else {
            s32 pressed;
            s32 button = 0x20;

            if (D_00171D38.fA8[hero->player] == 0) {
                button = 2;
            }
            if (hero->f2EE0 != 0 && hero->f3B8 < 0xA) {
                hero->f3B8 = 0xA;
            }
            if (hero->health > 0.0f &&
                (func_0048F878(button, 0xA, &pressed, hero->pad) != 0 ||
                 (func_0048F878(0x10, 0xA, &pressed, hero->pad) != 0 && hero->slots[0].item == 0xD)) &&
                slot == 0 && hero->state != 0x14 && hero->f3B8 == 0 &&
                !(hero->slots[0].item == 5 && (hero->state == 1 || hero->state == 0x1D)) &&
                !(hero->local != 0 && func_004A7C08(hero->ops->player_index(hero)) != 0)) {
                if (hero->slots[0].item == 0xD) {
                    if (hero->local != 0) {
                        func_00496D80(hero->ops->player_index(hero));
                    }
                    changed = 1;
                    hero->f3B8 += 0xA;
                } else {
                    if (hero->slots[0].item != 0 && hero->slots[0].item != 0xD) {
                        hero->equip.previous[0] = hero->slots[0].item;
                    }
                    hero->equip.wanted[slot] = 0xD;
                    if (hero->local != 0) {
                        func_00496D40(hero->ops->player_index(hero), 0xD, 0);
                    }
                    changed = 1;
                    if (hero->state == 0x91) {
                        hero->ops->set_state(hero, 0, 1, 0, 1);
                    }
                    hero->f3B8 += 0xA;
                }
            }
            if (hero->slots[0].item == 0xD) {
                if (hero->slots[0].moby->pvars->f12 != 0) {
                    vu0_q direction = hero->f2CF0;

                    hero->f5F0 = auto_aim_find_target(hero, 8.0f, hero->f2CE8, &direction, 90.0f, 90.0f, 0x11, 1);
                    hero->f5F4 = 1;
                }
            } else {
                hero->f5F0 = 0;
                hero->f5F4 = 0;
            }
        }
    }
    if (allowed != 0) {
        if ((func_0048F878(0x80, 3, 0, hero->pad) != 0 || hero->f266B != 0) && slot == 0 &&
            hero->slots[0].item != 1 && hero->f266C == 0 && hero->f2ED3 == 0) {
            if (hero->f266B != 0) {
                if (hero->slots[0].item != 0 && hero->slots[0].item != 0xD) {
                    hero->equip.previous[0] = hero->slots[0].item;
                }
            }
            hero->equip.wanted[slot] = 1;
            changed = 1;
            if (hero->local != 0 && is_online_game != 1) {
                func_00496D80(hero->ops->player_index(hero));
            }
            func_00496EE8();
        }
    }
    if (is_online_game != 1) {
        if (slot == 0 && hero->f25D4 == 0xF) {
            func_00496BD0(hero->ops->player_index(hero), 1);
            if (hero->slots[0].item != 2) {
                hero->equip.wanted[0] = 2;
                hero->equip.previous[0] = hero->slots[0].item;
                changed = 1;
                func_00496D40(hero->ops->player_index(hero), 2, 0);
            }
            hero->f2FC4 = 1;
        }
        if (slot == 0 && hero->f25D4 != 0xF && hero->slots[0].item == 2 && hero->f2EF4 == 0 && hero->equip.previous[0] != 0 &&
            hero->f266C == 0) {
            hero->equip.wanted[0] = hero->equip.previous[0];
            changed = 1;
            hero->equip.previous[0] = 0;
        }
    }
    if (slot == 0 && hero->f266C == 0 && hero->slots[0].item == 0xE && hero->equip.previous[0] != 0 && hero->equip.wanted[0] == 0) {
        changed = 1;
        hero->equip.wanted[0] = hero->equip.previous[0];
        if (hero->equip.previous[0] == 0xE) {
            hero->equip.wanted[0] = 1;
        }
    }
    hero->f2ED3 = 0;
    if (slot == 0 && hero->f266C == 0 && hero->slots[0].item == 0xE && hero->equip.previous[0] != 0 && hero->equip.wanted[0] == 0) {
        changed = 1;
        hero->equip.wanted[0] = hero->equip.previous[0];
        if (hero->equip.previous[0] == 0xE) {
            hero->equip.wanted[0] = 1;
        }
    }
    if (slot == 0) {
        if (hero->f266C != 0 && hero->slots[0].item != 0xE && hero->equip.wanted[0] != 0xE && hero->f25D4 != 0x14) {
            if (hero->slots[0].item != 0 && hero->slots[0].item != 0xD) {
                hero->equip.previous[0] = hero->slots[0].item;
            }
            changed = 1;
            hero->equip.wanted[0] = 0xE;
        }
        if (hero->f266C == 0 && hero->f2FC4 == 0 && hero->slots[0].item != 0xD &&
            (((hero->pad->pressed & 0x20) != 0 && hero->equip.wanted[0] != 0xD) || (hero->pad->pressed & 8) != 0) &&
            hero->f2666 == 0 && !(hero->state == 0x13 && hero->f370 < 8) && hero->state != 0x14) {
            s32 item = hero->chosen_items[slot];

            if (hero->slots[0].item != item && item != 0 && hero->f2EE0 == 0) {
                changed = 1;
                hero->equip.wanted[slot] = item;
                func_00496EE8();
            }
        }
    }
    if (*at(hero->equip.restore_previous, slot) != 0) {
        s32 item;

        *at(hero->equip.restore_previous, slot) = 0;
        item = *at(hero->equip.previous, slot);
        if (item != 0 && item != ((Hero *)(slot * 0x50 + (u8 *)hero))->slots[0].item &&
            (item == 0x14 || item == 1 || func_00548DA0(hero->inventory, item) != 0)) {
            s32 next = *at(hero->equip.previous, slot);
            s32 asis = next;

            if (next == 0x14) {
                next = 0;
            }
            if (asis != 1) {
                hero->chosen_items[slot] = next;
            }
            hero->equip.wanted[slot] = next;
            *at(hero->equip.previous, slot) = 0;
            if (hero->local != 0) {
                func_00496D40(hero->ops->player_index(hero), next, 0);
            }
            if (slot == 0) {
                weapon_def_get(hero->equip.wanted[0], 0)->f40 = 0x20;
            }
            changed = 1;
        }
    }
    was_requested = 0;
    if (*at(hero->equip.requested, slot) != 0 && hero->f2EE0 == 0) {
        if (*at(hero->equip.requested, slot) != *at(hero->equip.wanted, slot)) {
            s32 item;
            s32 kept;

            /* FAKEMATCH: a dead local. The disc still has the li of this test's 1 but not its branch: flow deletes the
             * dead assignments, jump2 then the branch around nothing, and the labels end cse's block, so the item is
             * read again below. */
            if (slot == 1 && hero->equip.previous[slot] == 0) {
                kept = *at(hero->equip.requested, slot);
                if (kept == 0x14) {
                    kept = 0;
                }
            }
            item = *at(hero->equip.requested, slot);
            if (item == 0x14) {
                *at(hero->equip.wanted, slot) = 0;
                hero->chosen_items[slot] = 0;
            } else if (is_online_game != 1 || hero->state != 0x15) {
                *at(hero->equip.wanted, slot) = item;
                if (item != 1) {
                    hero->chosen_items[slot] = item;
                }
                if (slot == 0) {
                    weapon_def_get(hero->equip.wanted[0], 0)->f40 = 0x20;
                }
            }
            changed = 1;
            was_requested = 1;
        } else {
            *at(hero->equip.requested, slot) = 0;
        }
    }
    if (slot == 0 && hero->f2EE8 != 0 &&
        (changed != 0 || (hero->equip.requested[0] != 0 && hero->equip.requested[0] != hero->equip.wanted[0])) && hero->equip.wanted[0] != 0xE &&
        hero->equip.wanted[0] != 1) {
        hero->equip.wanted[0] = 0;
        changed = 0;
        hero->equip.loading_item = 0;
        hero->equip.requested[0] = 0;
    }
    if (((Hero *)(slot * 0x50 + (u8 *)hero))->slots[0].f1C == 2) {
        changed = 0;
    }
    if (((Hero *)(slot * 0x50 + (u8 *)hero))->slots[0].f1C == 1) {
        if (((Hero *)(slot * 0x50 + (u8 *)hero))->slots[0].f19 == 0) {
            ((Hero *)(slot * 0x50 + (u8 *)hero))->slots[0].f19 = ((Hero *)(slot * 0x50 + (u8 *)hero))->slots[0].f1D;
        }
    }
    if (func_00453568(&((Hero *)(slot * 0x50 + (u8 *)hero))->slots[0].f19) == 0) {
        s32 kept;

        /* FAKEMATCH: a dead local again. The disc still loads f266C here, but the branch on it is gone: flow deletes the
         * dead assignments and jump2 the branch around nothing, behind the last pass that could delete the load. */
        if (hero->f266C != 0 && slot == 0) {
            kept = hero->equip.previous[slot];
            if (kept == 0x14) {
                kept = 0;
            }
        }
        if (hero->equip.wanted[slot] != 0xD) {
            changed = 0;
        }
    }
    if (slot == 0) {
        if (changed != 0) {
            if (hero->slots[0].moby != 0 && hero->slots[0].moby->state != 0xFE && hero->slots[0].moby->state != 0xFD) {
                func_004E1A58(hero->slots[0].moby, 1);
            }
            changed = 0;
            hero->equip.loading_item = hero->equip.wanted[slot];
        }
        if (hero->equip.loading_item != 0) {
            s32 kind = weapon_def_get(hero->equip.loading_item, 0)->f20;

            if (func_00439D28(kind) == 0) {
                func_00439B00(kind, hero->player);
            } else {
                changed = 1;
                hero->equip.wanted[slot] = hero->equip.loading_item;
                hero->equip.loading_item = 0;
            }
        }
    }
    if (changed != 0) {
        ((Hero *)(slot * 0x50 + (u8 *)hero))->slots[0].f20 = 3;
        func_00514A58(hero);
        hero->f1870 = rand_int(0x32, 0x5A);
        if (hero->f265A != 0) {
            func_005168E0(hero);
        }
        if (slot == 0) {
            if (hero->local != 0) {
                if (hero->equip.wanted[0] == 0xD && func_004A7DB0(hero->ops->player_index(hero)) != 0xD) {
                    hero->equip.f64 = func_004A7DB0(hero->ops->player_index(hero));
                    func_00496D60(hero->ops->player_index(hero), hero->equip.wanted[0]);
                } else if (((Hero *)(slot * 0x50 + (u8 *)hero))->slots[0].item == 0xD && func_004A7DB0(hero->ops->player_index(hero)) == 0xD) {
                    func_00496D60(hero->ops->player_index(hero), hero->equip.f64);
                }
            }
            if (((Hero *)(slot * 0x50 + (u8 *)hero))->slots[0].item == 6 && ((Hero *)(slot * 0x50 + (u8 *)hero))->slots[0].moby != 0 && ((Hero *)(slot * 0x50 + (u8 *)hero))->slots[0].moby->class_id == 0x2094) {
                s32 *held = (s32 *)((Hero *)(slot * 0x50 + (u8 *)hero))->slots[0].moby->pvars;

                if (held != 0 && *held != 0) {
                    moby_delete(*held);
                    *held = 0;
                }
            }
            switch (hero->equip.wanted[slot]) {
            case 5:
                hero->f1A90 = 207.0f;
                break;
            case 4:
                hero->f1A90 = 120.0f;
                break;
            case 2:
                hero->f1A90 = 35.0f;
                break;
            case 3:
                hero->f1A90 = 30.0f;
                break;
            case 1:
            case 14:
                hero->f1A90 = 0.0f;
                break;
            default:
                hero->f1A90 = 20.0f;
                break;
            }
            hero->f1A50 &= ~0x20;
        }
        ((Hero *)(slot * 0x50 + (u8 *)hero))->slots[0].f1A = 0;
        *at(hero->equip.requested, slot) = 0;
        hero->f266B = 0;
        hero->f266C = 0;
        if (((Hero *)(slot * 0x50 + (u8 *)hero))->slots[0].moby != 0 && ((Hero *)(slot * 0x50 + (u8 *)hero))->slots[0].moby->moby_class->fC >= 3) {
            moby_set_anim(((Hero *)(slot * 0x50 + (u8 *)hero))->slots[0].moby, 2, 2, 0.0f);
        }
        if (((Hero *)(slot * 0x50 + (u8 *)hero))->slots[0].f4 != 0 && slot != 3 && ((Hero *)(slot * 0x50 + (u8 *)hero))->slots[0].f4->moby_class->fC >= 3) {
            moby_set_anim(((Hero *)(slot * 0x50 + (u8 *)hero))->slots[0].f4, 2, 2, 0.0f);
        }
        ((Hero *)(slot * 0x50 + (u8 *)hero))->slots[0].f24 = 3;
    } else if (was_requested != 0) {
        hero->equip.wanted[slot] = 0;
    }
    if (is_online_game != 1 && slot == 0) {
        if (previous_choice != hero->chosen_items[0] && hero->chosen_items[0] != 0) {
            D_00171B40.f27[hero->player] = hero->chosen_items[0];
        }
    }
}
