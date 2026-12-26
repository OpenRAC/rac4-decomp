/* cflags: @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad000[0x1C0];
    s32 f1C0;
    u8 pad1C4[0x224 - 0x1C4];
    u8 f224;
} DeathVars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    DeathVars *vars;
    u8 padB0[0xBC - 0xB0];
    s16 class_id;
    u8 padBE[0x100 - 0xBE];
} Moby;

typedef struct {
    s32 f0;
    s32 f4;
    u8 pad08[0x44 - 8];
    u8 tracks_kill_credit;
    u8 pad45;
    u8 weapon;
} Hit;

typedef struct {
    u8 pad000[0x2B0];
    Moby *f2B0;
} Ride;

typedef struct {
    u8 pad0000[0x22F0];
    s32 weapon_moby;
    u8 pad22F4[0x2318 - 0x22F4];
    s32 weapon_slot;
    u8 pad231C[0x26A4 - 0x231C];
    s32 f26A4;
    u8 pad26A8[0x26E4 - 0x26A8];
    u8 *inventory;
    u8 pad26E8[0x2ED2 - 0x26E8];
    u8 f2ED2[0x2EF4 - 0x2ED2];
    Ride *vehicle;
    u8 pad2EF8[0x2F10 - 0x2EF8];
    s32 player_index;
    u8 pad2F14[0x2FB8 - 0x2F14];
    u8 f2FB8;
} Player;

typedef struct {
    u8 pad00[0x28];
    u8 f28;
} Kind;

typedef struct {
    s32 f0;
    s32 pending_bolts;
    s32 experience;
    u8 pad0C[0x14 - 0xC];
    f32 f14;
    u8 pad18[0x1E - 0x18];
    u8 bolt_multiplier;
    u8 pad1F[0x29 - 0x1F];
    u8 f29[4];
} State;

typedef struct {
    s32 f0;
    f32 wown_levels[20];
} Share;

typedef struct {
    void (*f0)(vu0_q *, s32, s32);
    s32 f4;
    s32 (*f8)(void);
} Hook;

extern void effect_189a_spawn(vu0_q, s32, s32);
extern s32 game_is_challenge_mode(void);
extern void message_request_once(s32, s32, s32);
extern s32 challenge_reward_experience(Moby *);
extern s32 challenge_reward_bolts(Moby *);
extern Hook *class_vtable_get(s32, s32, s32);
extern f32 rand_range(f32, f32);
extern s32 weapon_pending_level_up_add(s32);
extern s32 weapon_pending_level_up_remove(s32);
extern s32 weapon_slot8_add_experience(void);
extern void kill_credit_award_experience(Share *, s32);
extern s32 bolt_drops_spawn(Moby *, s32, s32);
extern void bolt_multiplier_advance(void);
extern Hit *moby_get_damage_vars(Moby *);
extern void moby_clear_tint(Moby *, void *);
extern s16 moby_get_target_flags(Moby *);
extern s32 kill_credit_claim_record(Moby *);
extern s32 func_004FBDD0(s32);
extern void moby_class_count_increment(s32);
extern Player *local_hero_get(s32);
extern s32 weapon_is_withheld(Player *, s32);
extern s32 weapon_add_experience(u8 *, s32, s32);
extern Kind *weapon_def_get(s32, s32);
extern void weapon_level_up(u8 *, s32, s32, u8 *, s32, s32);
extern s32 alpha_mod_installed_count(u8 *, s32, s32);

extern State player_progress;
extern s32 *hero_count_ptr;
extern s32 current_level;
extern Player *D_0021EDB8;
extern s32 is_online_game;
extern s32 D_0021EDD8;
extern s32 current_challenge_index;
extern Moby *moby_array;
extern Share kill_credit_records[];
extern Player *hero_list[];
extern f32 level_experience_multipliers[];
extern f32 challenge_mode_bolt_scale[];

/* Pays for a destroyed object: experience for the players' weapons, bolts, the hooks of the pickups and the count of its class. */
void moby_destroy_reward(Moby *moby) {
    Hit *damage_vars;
    s32 no_multiplier;
    s32 experience;
    s32 count;
    s32 bolts;
    f32 share;

    if (is_online_game == 1)
        return;
    moby_clear_tint(moby, 0);
    damage_vars = moby_get_damage_vars(moby);
    if (moby_get_target_flags(moby) & 7)
        return;
    no_multiplier = 0;
    if (current_level == 1 || current_level == 21) {
        if (current_challenge_index != 8 && current_challenge_index != 10 && current_challenge_index != 11 && current_challenge_index != 37)
            no_multiplier = 1;
    }
    experience = challenge_reward_experience(moby);
    if (game_is_challenge_mode() && !no_multiplier)
        experience = experience * level_experience_multipliers[(current_level - 1) % 20];
    if (damage_vars != 0) {
        s32 weapon = damage_vars->weapon;
        Player *player = local_hero_get(0);

        if (player != 0) {
            s32 slot;

            if (weapon == 200 || weapon == -1)
                slot = player->weapon_slot;
            else
                slot = weapon;
            experience += (s32)(alpha_mod_installed_count(player->inventory, slot, 6) * 0.5f * experience);
        }
    }
    player_progress.experience += experience;
    if (game_is_challenge_mode())
        share = experience * 1.5f;
    else
        share = experience * 0.25f;
    if (hero_list[0]->f2FB8 == 0)
        player_progress.f14 += share;
    if (damage_vars != 0) {
        if (damage_vars->tracks_kill_credit != 0) {
            s32 index = kill_credit_claim_record(moby);

            if (index != -1)
                kill_credit_award_experience(&kill_credit_records[index], experience);
        } else if (is_online_game == 0 && D_0021EDD8 == 0) {
            s32 slot = D_0021EDB8->weapon_slot;
            s32 level = D_0021EDB8->weapon_moby;
            s32 weapon = damage_vars->weapon;
            Kind *weapon_def;
            s32 i;

            if ((u32)(weapon - 2) < 18)
                slot = weapon;
            weapon_def = weapon_def_get(slot, 0);
            if (weapon_def != 0 && weapon_def->f28 == 0)
                slot = D_0021EDB8->f26A4;
            for (i = 0; i < 4; i++) {
                if (player_progress.f29[i] == slot)
                    experience = 0;
            }
            weapon_def = weapon_def_get(slot, 0);
            if ((u32)(slot - 2) < 18 && weapon_def->f28 != 0 && D_0021EDB8->vehicle == 0 &&
                !(weapon == 0xFF && hero_list[0]->vehicle != 0 && hero_list[0]->vehicle->f2B0 != 0 &&
                  hero_list[0]->vehicle->f2B0->class_id == 0x263E)) {
                s32 raised = 0;
                s32 show;
                s32 later;
                s32 none;

                if (slot != 8) {
                    if (!weapon_is_withheld(D_0021EDB8, slot))
                        raised = weapon_add_experience(D_0021EDB8->inventory, slot, experience);
                } else {
                    raised = weapon_slot8_add_experience();
                }
                none = weapon == 0xFF;
                show = raised;
                later = 0;
                if (weapon == 200 || none || D_0021EDB8->vehicle != 0) {
                    later = 1;
                    if (show)
                        weapon_pending_level_up_add(slot);
                } else {
                    s32 found = weapon_pending_level_up_remove(slot);

                    show = (show != 0) | (found != 0);
                }
                if (show && !later)
                    weapon_level_up(D_0021EDB8->inventory, slot, level, D_0021EDB8->f2ED2, 0, D_0021EDB8->vehicle == 0);
            }
        } else {
            s32 weapon = damage_vars->weapon;
            s32 first = 0;
            s32 none = weapon == 0xFF;
            s32 i;

            if (is_online_game == 0 && D_0021EDD8 == 1) {
                s32 i;

                for (i = 0; i < hero_count_ptr[0]; i++) {
                    s32 slot = local_hero_get(i)->weapon_slot;
                    Kind *weapon_def = weapon_def_get(slot, 0);

                    if (weapon == slot && weapon_def != 0 && weapon_def->f28 != 0 && weapon >= 2 && weapon < 20) {
                        first = i;
                        break;
                    }
                }
            }
            for (i = first; !none && i < hero_count_ptr[0]; i++) {
                Player *player = local_hero_get(i);
                s32 slot = player->weapon_slot;
                s32 level = player->weapon_moby;
                Kind *weapon_def;
                s32 own_level = 8;

                if ((u32)(weapon - 2) < 18)
                    slot = weapon;
                weapon_def = weapon_def_get(slot, 0);
                if (weapon_def != 0 && weapon_def->f28 == 0)
                    slot = player->f26A4;
                weapon_def = weapon_def_get(slot, 0);
                if ((u32)(slot - 2) < 18 && weapon_def != 0 && weapon_def->f28 != 0 && !weapon_is_withheld(D_0021EDB8, slot)) {
                    if (slot == own_level && weapon_slot8_add_experience())
                        weapon_level_up(player->inventory, 8, level, player->f2ED2, player->player_index, 1);
                    else if (weapon_add_experience(player->inventory, slot, experience))
                        weapon_level_up(player->inventory, slot, level, player->f2ED2, player->player_index, 1);
                }
            }
        }
    }
    count = 4;
    switch (moby->class_id) {
    case 0x99C:
    case 0x2051:
    case 0x23FF:
    case 0x253B:
    case 0x2695:
    case 0x26E0:
        count = 3;
        break;
    case 0x246D:
    case 0x24D3:
    case 0x2570:
        count = 8;
        break;
    case 0x20A1:
    case 0x24F9:
    case 0x26E1:
        count = 9;
        break;
    case 0x20B5:
    case 0x20BE:
    case 0x24BA:
    case 0x2510:
        count = 12;
        break;
    case 0x205C:
    case 0x20C4:
    case 0x20EC:
        count = 10;
        break;
    }
    bolts = challenge_reward_bolts(moby);
    if (!no_multiplier && game_is_challenge_mode()) {
        bolts = bolts * challenge_mode_bolt_scale[(current_level - 1) % 20];
        message_request_once(0x297B, 0x2F2, 2);
    }
    if (is_online_game != 1 && damage_vars != 0) {
        s32 weapon = damage_vars->weapon;
        Player *player = local_hero_get(0);
        s32 luck;

        bolts = bolts * ((player_progress.bolt_multiplier + 1) + alpha_mod_installed_count(player->inventory, weapon, 7) * 0.5f);
        luck = alpha_mod_installed_count(player->inventory, weapon, 8);
        if (rand_range(0.0f, 1.0f) < luck * 0.1f)
            effect_189a_spawn(moby->position, 3, 0);
    } else {
        bolts = player_progress.bolt_multiplier * bolts + bolts;
    }
    player_progress.pending_bolts = bolt_drops_spawn(moby, bolts + player_progress.pending_bolts, count);
    if (damage_vars != 0) {
        Hook *hook = class_vtable_get(0x2102, 0x11, 0xC);

        if (!(hook != 0 && hook->f8 != 0 && hook->f8())) {
            s32 left = func_004FBDD0(damage_vars->f4);
            s32 i;
            Hook *hook = class_vtable_get(0xAE0, 0, 4);

            if (hook != 0 && hook->f0 != 0) {
                for (i = 0; i < left; i++)
                    hook->f0(&moby->position, -1, -1);
            }
        }
    }
    if (moby->class_id == 0x20EC) {
        Moby *other = moby_array + moby->vars->f1C0;

        if (other->vars->f224 != 0)
            moby_class_count_increment(0x2722);
        else
            moby_class_count_increment(0x2039);
    } else if (moby->class_id != 0x213A && moby->class_id != 0x213B) {
        moby_class_count_increment(moby->class_id);
    }
    bolt_multiplier_advance();
}
