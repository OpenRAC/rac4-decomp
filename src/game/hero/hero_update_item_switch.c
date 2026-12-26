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
} PVars;

typedef struct {
    u8 pad0[0xC];
    u8 sequence_count; /* animations */
} MobyClass;

struct Moby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 state; /* state */
    u8 pad21[3];
    MobyClass *moby_class;
    Moby *next; /* next */
    u8 pad2C[0x80];
    PVars *pvars;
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
    Moby *second_moby;
    u8 pad8[0x11];
    u8 switch_timer;
    u8 f1A;
    u8 pad1B;
    u8 f1C; /* state */
    u8 switch_frames;
    u8 pad1E[2];
    s32 f20;
    s32 f24;
    s32 item; /* item */
    u8 pad2C[0x24];
} HeroGadgetSlot;

typedef struct {
    s32 requested[6];        /* the items asked for */
    s32 wanted[6];           /* the items to hold */
    s32 previous[6];         /* the items held before */
    s32 restore_previous[6]; /* go back to the item held before */
    s32 loading_item;        /* the item whose class is being loaded */
    s32 current_weapon;
} HeroEquipment;

struct Hero {
    u8 pad0[0x14];
    HeroOps *ops;
    u8 pad18[0x88];
    vu0_q pos;
    u8 padB0[0x2C0];
    s32 state_frames;
    u8 pad374[0x44];
    s16 item_switch_cooldown;
    u8 pad3BA[0x236];
    s32 auto_aim_target;
    s16 strafe_timer;
    u8 pad5F6[0x127A];
    s32 look_timer;
    u8 pad1874[0x1DC];
    u16 view_flags;
    u8 pad1A52[0x3E];
    f32 aim_distance;
    u8 pad1A94[0x85C];
    HeroGadgetSlot slots[4];
    u8 pad2430[0x80];
    s32 chosen_items[5]; /* the items chosen */
    u8 pad24C4[0x108];
    s32 state; /* state */
    u8 pad25D0[4];
    s32 state_type;
    u8 pad25D8[0x82];
    u8 is_firing;
    u8 pad265B[9];
    u8 item_switch_blocked;
    u8 pad2665;
    u8 wrench_forced;
    u8 pad2667[4];
    u8 wrench_requested;
    u8 stowed_for_hook;
    u8 local; /* played at this console */
    u8 pad266E[6];
    HeroEquipment equip;
    u8 pad26DC[8];
    s32 inventory;
    u8 pad26E8[0x600];
    f32 view_camera_yaw;
    u8 pad2CEC[4];
    vu0_q view_camera_basis;
    u8 pad2D00[0x120];
    f32 health; /* health */
    u8 pad2E24[0xAF];
    u8 f2ED3;
    u8 pad2ED4[0xC];
    s32 f2EE0;
    u8 pad2EE4[4];
    s32 carried_moby;
    u8 pad2EEC[8];
    s32 vehicle;
    u8 pad2EF8[8];
    Pad *pad;
    u8 pad2F04[0xC];
    s32 player; /* player */
    u8 pad2F14[0xB0];
    u8 f2FC4;
};

typedef struct {
    u8 pad0[0x20];
    s16 kind; /* class */
    u8 pad22[0x1E];
    s16 f40;
} WeaponDef;

typedef struct {
    u8 pad0[0xA8];
    u8 fA8[4];
} Options;

typedef struct {
    u8 pad0[0x27];
    u8 chosen_item[4];
} PlayerProgress;

extern Options game_settings;
extern PlayerProgress player_progress;
extern s32 current_level;
extern s32 is_online_game;
extern s32 current_challenge_index;
extern u8 D_00220BAC;
extern Moby *D_00221414;
extern s32 D_00241B00[];

extern void sound_bank_stream_set_pending(u32, s32);
extern s32 sound_bank_stream_is_busy(s32);
extern s32 timer_tick_byte(u8 *);
extern void moby_delete(s32);
extern s32 rand_int(s32, s32);
extern void moby_set_anim(Moby *, s32, s32, f32);
extern s32 pad_pressed_within(s32, s32, s32 *, Pad *);
extern void ui_player_set_weapon_override_forward(s32, s32);
extern void weapon_set_current_forward(s32, s32, s32);
extern void func_00496D60(s32, s32);
extern void quick_select_clear_weapon_override_forward(s32);
extern void ui_weapon_huds_mark_dirty(void);
extern s32 quick_select_is_transitioning(s32);
extern s32 weapon_get_current(s32);
extern void sound_stop_moby_voices(Moby *, s32);
extern Hero *hero_get_local_array(void);
extern void func_00514A58(Hero *);
extern s32 auto_aim_find_target(Hero *, f32, f32, vu0_q *, f32, f32, s32, s32);
extern void hero_cancel_weapon_action(Hero *);
extern WeaponDef *weapon_def_get(s32, s32);
extern s32 weapon_is_owned(s32, s32);

/* The distance between two points on the ground plane. */
static __inline__ f32 distance_xy(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q way = vu0_sub_xyz(a, b);

    way = vu0_mul(way, way);
    way = vu0_sum_xy(way);
    return vu0_read_x(vu0_sqrt(way, saved));
}

/* The ground-plane distance from a moby to the hero, or to the hero returned by `hero_get_local_array`
   when none is given. */
static __inline__ f32 distance_to(Hero *hero, Moby *moby) {
    if (hero == 0) {
        hero = hero_get_local_array();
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
    if (slot == 0 && hero->wrench_forced != 0 && hero->slots[0].item != 1) {
        hero->wrench_requested = 1;
        hero->stowed_for_hook = 0;
    }
    if (hero->local != 0 && slot == 0 && hero->slots[0].item == 1 && hero->equip.previous[0] == 0) {
        if (weapon_get_current(hero->ops->player_index(hero)) != 0) {
            hero->chosen_items[0] = weapon_get_current(hero->ops->player_index(hero));
        }
    }
    if (hero->item_switch_blocked != 0 && slot == 0 && (hero->wrench_requested == 0 || hero->slots[0].item == 1)) {
        hero->wrench_requested = 0;
        return;
    }
    changed = 0;
    allowed = 1;
    if (is_online_game == 1 && weapon_is_owned(hero->inventory, 0xD) != 0) {
        if (D_00220BAC != 0) {
            if (pad_pressed_within(0x80, 3, 0, hero->pad) != 0 && slot == 0 && hero->slots[0].item != 0xD) {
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
                        weapon_set_current_forward(hero->ops->player_index(hero), 0xD, 0);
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

            if (game_settings.fA8[hero->player] == 0) {
                button = 2;
            }
            if (hero->f2EE0 != 0 && hero->item_switch_cooldown < 0xA) {
                hero->item_switch_cooldown = 0xA;
            }
            if (hero->health > 0.0f &&
                (pad_pressed_within(button, 0xA, &pressed, hero->pad) != 0 ||
                 (pad_pressed_within(0x10, 0xA, &pressed, hero->pad) != 0 && hero->slots[0].item == 0xD)) &&
                slot == 0 && hero->state != 0x14 && hero->item_switch_cooldown == 0 &&
                !(hero->slots[0].item == 5 && (hero->state == 1 || hero->state == 0x1D)) &&
                !(hero->local != 0 && quick_select_is_transitioning(hero->ops->player_index(hero)) != 0)) {
                if (hero->slots[0].item == 0xD) {
                    if (hero->local != 0) {
                        quick_select_clear_weapon_override_forward(hero->ops->player_index(hero));
                    }
                    changed = 1;
                    hero->item_switch_cooldown += 0xA;
                } else {
                    if (hero->slots[0].item != 0 && hero->slots[0].item != 0xD) {
                        hero->equip.previous[0] = hero->slots[0].item;
                    }
                    hero->equip.wanted[slot] = 0xD;
                    if (hero->local != 0) {
                        weapon_set_current_forward(hero->ops->player_index(hero), 0xD, 0);
                    }
                    changed = 1;
                    if (hero->state == 0x91) {
                        hero->ops->set_state(hero, 0, 1, 0, 1);
                    }
                    hero->item_switch_cooldown += 0xA;
                }
            }
            if (hero->slots[0].item == 0xD) {
                if (hero->slots[0].moby->pvars->f12 != 0) {
                    vu0_q direction = hero->view_camera_basis;

                    hero->auto_aim_target = auto_aim_find_target(hero, 8.0f, hero->view_camera_yaw, &direction, 90.0f, 90.0f, 0x11, 1);
                    hero->strafe_timer = 1;
                }
            } else {
                hero->auto_aim_target = 0;
                hero->strafe_timer = 0;
            }
        }
    }
    if (allowed != 0) {
        if ((pad_pressed_within(0x80, 3, 0, hero->pad) != 0 || hero->wrench_requested != 0) && slot == 0 &&
            hero->slots[0].item != 1 && hero->stowed_for_hook == 0 && hero->f2ED3 == 0) {
            if (hero->wrench_requested != 0) {
                if (hero->slots[0].item != 0 && hero->slots[0].item != 0xD) {
                    hero->equip.previous[0] = hero->slots[0].item;
                }
            }
            hero->equip.wanted[slot] = 1;
            changed = 1;
            if (hero->local != 0 && is_online_game != 1) {
                quick_select_clear_weapon_override_forward(hero->ops->player_index(hero));
            }
            ui_weapon_huds_mark_dirty();
        }
    }
    if (is_online_game != 1) {
        if (slot == 0 && hero->state_type == 0xF) {
            ui_player_set_weapon_override_forward(hero->ops->player_index(hero), 1);
            if (hero->slots[0].item != 2) {
                hero->equip.wanted[0] = 2;
                hero->equip.previous[0] = hero->slots[0].item;
                changed = 1;
                weapon_set_current_forward(hero->ops->player_index(hero), 2, 0);
            }
            hero->f2FC4 = 1;
        }
        if (slot == 0 && hero->state_type != 0xF && hero->slots[0].item == 2 && hero->vehicle == 0 && hero->equip.previous[0] != 0 &&
            hero->stowed_for_hook == 0) {
            hero->equip.wanted[0] = hero->equip.previous[0];
            changed = 1;
            hero->equip.previous[0] = 0;
        }
    }
    if (slot == 0 && hero->stowed_for_hook == 0 && hero->slots[0].item == 0xE && hero->equip.previous[0] != 0 && hero->equip.wanted[0] == 0) {
        changed = 1;
        hero->equip.wanted[0] = hero->equip.previous[0];
        if (hero->equip.previous[0] == 0xE) {
            hero->equip.wanted[0] = 1;
        }
    }
    hero->f2ED3 = 0;
    if (slot == 0 && hero->stowed_for_hook == 0 && hero->slots[0].item == 0xE && hero->equip.previous[0] != 0 && hero->equip.wanted[0] == 0) {
        changed = 1;
        hero->equip.wanted[0] = hero->equip.previous[0];
        if (hero->equip.previous[0] == 0xE) {
            hero->equip.wanted[0] = 1;
        }
    }
    if (slot == 0) {
        if (hero->stowed_for_hook != 0 && hero->slots[0].item != 0xE && hero->equip.wanted[0] != 0xE && hero->state_type != 0x14) {
            if (hero->slots[0].item != 0 && hero->slots[0].item != 0xD) {
                hero->equip.previous[0] = hero->slots[0].item;
            }
            changed = 1;
            hero->equip.wanted[0] = 0xE;
        }
        if (hero->stowed_for_hook == 0 && hero->f2FC4 == 0 && hero->slots[0].item != 0xD &&
            (((hero->pad->pressed & 0x20) != 0 && hero->equip.wanted[0] != 0xD) || (hero->pad->pressed & 8) != 0) &&
            hero->wrench_forced == 0 && !(hero->state == 0x13 && hero->state_frames < 8) && hero->state != 0x14) {
            s32 item = hero->chosen_items[slot];

            if (hero->slots[0].item != item && item != 0 && hero->f2EE0 == 0) {
                changed = 1;
                hero->equip.wanted[slot] = item;
                ui_weapon_huds_mark_dirty();
            }
        }
    }
    if (*at(hero->equip.restore_previous, slot) != 0) {
        s32 item;

        *at(hero->equip.restore_previous, slot) = 0;
        item = *at(hero->equip.previous, slot);
        if (item != 0 && item != ((Hero *)(slot * 0x50 + (u8 *)hero))->slots[0].item &&
            (item == 0x14 || item == 1 || weapon_is_owned(hero->inventory, item) != 0)) {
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
                weapon_set_current_forward(hero->ops->player_index(hero), next, 0);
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
    if (slot == 0 && hero->carried_moby != 0 &&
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
        if (((Hero *)(slot * 0x50 + (u8 *)hero))->slots[0].switch_timer == 0) {
            ((Hero *)(slot * 0x50 + (u8 *)hero))->slots[0].switch_timer = ((Hero *)(slot * 0x50 + (u8 *)hero))->slots[0].switch_frames;
        }
    }
    if (timer_tick_byte(&((Hero *)(slot * 0x50 + (u8 *)hero))->slots[0].switch_timer) == 0) {
        s32 kept;

        /* FAKEMATCH: a dead local again. The disc still loads f266C here, but the branch on it is gone: flow deletes the
         * dead assignments and jump2 the branch around nothing, behind the last pass that could delete the load. */
        if (hero->stowed_for_hook != 0 && slot == 0) {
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
                sound_stop_moby_voices(hero->slots[0].moby, 1);
            }
            changed = 0;
            hero->equip.loading_item = hero->equip.wanted[slot];
        }
        if (hero->equip.loading_item != 0) {
            s32 kind = weapon_def_get(hero->equip.loading_item, 0)->kind;

            if (sound_bank_stream_is_busy(kind) == 0) {
                sound_bank_stream_set_pending(kind, hero->player);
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
        hero->look_timer = rand_int(0x32, 0x5A);
        if (hero->is_firing != 0) {
            hero_cancel_weapon_action(hero);
        }
        if (slot == 0) {
            if (hero->local != 0) {
                if (hero->equip.wanted[0] == 0xD && weapon_get_current(hero->ops->player_index(hero)) != 0xD) {
                    hero->equip.current_weapon = weapon_get_current(hero->ops->player_index(hero));
                    func_00496D60(hero->ops->player_index(hero), hero->equip.wanted[0]);
                } else if (((Hero *)(slot * 0x50 + (u8 *)hero))->slots[0].item == 0xD && weapon_get_current(hero->ops->player_index(hero)) == 0xD) {
                    func_00496D60(hero->ops->player_index(hero), hero->equip.current_weapon);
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
                hero->aim_distance = 207.0f;
                break;
            case 4:
                hero->aim_distance = 120.0f;
                break;
            case 2:
                hero->aim_distance = 35.0f;
                break;
            case 3:
                hero->aim_distance = 30.0f;
                break;
            case 1:
            case 14:
                hero->aim_distance = 0.0f;
                break;
            default:
                hero->aim_distance = 20.0f;
                break;
            }
            hero->view_flags &= ~0x20;
        }
        ((Hero *)(slot * 0x50 + (u8 *)hero))->slots[0].f1A = 0;
        *at(hero->equip.requested, slot) = 0;
        hero->wrench_requested = 0;
        hero->stowed_for_hook = 0;
        if (((Hero *)(slot * 0x50 + (u8 *)hero))->slots[0].moby != 0 && ((Hero *)(slot * 0x50 + (u8 *)hero))->slots[0].moby->moby_class->sequence_count >= 3) {
            moby_set_anim(((Hero *)(slot * 0x50 + (u8 *)hero))->slots[0].moby, 2, 2, 0.0f);
        }
        if (((Hero *)(slot * 0x50 + (u8 *)hero))->slots[0].second_moby != 0 && slot != 3 && ((Hero *)(slot * 0x50 + (u8 *)hero))->slots[0].second_moby->moby_class->sequence_count >= 3) {
            moby_set_anim(((Hero *)(slot * 0x50 + (u8 *)hero))->slots[0].second_moby, 2, 2, 0.0f);
        }
        ((Hero *)(slot * 0x50 + (u8 *)hero))->slots[0].f24 = 3;
    } else if (was_requested != 0) {
        hero->equip.wanted[slot] = 0;
    }
    if (is_online_game != 1 && slot == 0) {
        if (previous_choice != hero->chosen_items[0] && hero->chosen_items[0] != 0) {
            player_progress.chosen_item[hero->player] = hero->chosen_items[0];
        }
    }
}
