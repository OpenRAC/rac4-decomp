#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 f0;
    s32 value;
    s32 limit;
    u32 fC;
    f32 f10[4];
} __attribute__((packed, aligned(4))) WeaponStatSlot;
const WeaponStatSlot *weapon_level_stats_get(s32 kind, s32 level);

extern s32 message_request_once(s16 a, s16 b, s32 c);
extern s32 rand_below(s32 a0);
extern void hud_popup_show_text_id_ntsc(s32 a0, s32 a1);
extern s32 func_00512748(u8 *);
extern s16 weapon_get_level(s32 arg0, s32 arg1);
extern void weapon_set_experience(u8 *a0, s32 a1, s32 a2);
extern s32 weapon_get_experience(u8 *a0, s32 a1);
extern s32 weapon_add_experience(void *inventory, s32 slot, s32 amount);
extern void *weapon_def_get(s32 arg0, s32 arg1);
extern s32 weapon_is_upgraded(s32, s32);
extern void weapon_unlock(s32 a0, s32 a1, s32 a2);
extern s32 current_level;
extern s32 match_rules;
extern s32 is_online_game;
extern s32 D_0021EE58;
extern u8 message_records[];
extern s32 hero_list_short[];
extern u8 match_stats_short[];

/* In multiplayer, credits the hero for a hit described by a record: adds points by the hit's
   kind to two per-player counters and, against an opponent, counts toward upgrading the weapon,
   upgrading it at its limit. */
void hero_score_weapon_hit(u8 *hero, u8 *report) {
    void *target;
    const WeaponStatSlot *slot_stats;
    void *weapon_def;
    void *p;
    u8 *temp_a1;
    u8 *base;
    u16 *temp_v0_5;
    u16 *temp_v0_6;
    u8 *tbl2;
    s32 off;
    s32 level;
    s32 temp_v0_4;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 weapon;
    s32 temp_a0_2;
    s32 points;
    s32 var_a2;
    s32 var_v1;
    s32 temp_hi;
    s32 temp_v1;
    s32 idx;
    WeaponStatSlot stats;

    if (is_online_game == 1) {
        if (report != NULL) {
            s32 temp_a0 = (s8) report[3];
            weapon_def = NULL;
            if (temp_a0 > 0) {
                weapon_def = weapon_def_get(temp_a0, 0);
            }
            level = weapon_get_level(*(s32 *) (hero + 0x26E4), (s8) report[3]);
            temp_a0_2 = (s8) report[3];
            if (temp_a0_2 > 0) {
                slot_stats = weapon_level_stats_get(temp_a0_2, level);
            } else {
                slot_stats = NULL;
            }
            temp_v1 = (s8) report[2];
            target = NULL;
            if (temp_v1 >= 0) {
                target = (void *) hero_list_short[temp_v1];
            }
            if ((target != NULL) && (*(s32 *) ((u8 *) target + 0x2F14) != *(s32 *) (hero + 0x2F14))) {
                if (*(s32 *) (report + 0xC) & 8) {
                    points = *(s8 *) ((u8 *) match_rules + 0x45);
                    p = match_rules;
                } else if (*(s32 *) (report + 0xC) & 2) {
                    points = *(s8 *) ((u8 *) match_rules + 0x48);
                    p = match_rules;
                } else if (*(s32 *) (report + 0xC) & 0x10) {
                    points = *(s8 *) ((u8 *) match_rules + 0x47);
                    p = match_rules;
                } else if (*(s32 *) (report + 0xC) & 4) {
                    points = *(s8 *) ((u8 *) match_rules + 0x49);
                    p = match_rules;
                } else {
                    if (*(s32 *) (report + 0xC) & 1) {
                        points = *(s8 *) ((u8 *) match_rules + 0x46);
                    } else {
                        points = *(s8 *) ((u8 *) match_rules + 0x44);
                    }
                    p = match_rules;
                }
                if ((*(s32 *) (report + 0xC) & 0x20) && (temp_v0_4 = *(s8 *) ((u8 *) p + 0x4A)) != 0) {
                    temp_v1_2 = *(s32 *) (hero + 0x2F20);
                    points *= temp_v0_4;
                    if (temp_v1_2 != 0) {
                        *(s32 *) (hero + 0x2F20) = 0;
                        points += (temp_v1_2 * temp_v0_4) - temp_v1_2;
                    }
                } else {
                    *(s32 *) (hero + 0x2F20) = points;
                }
                idx = func_00512748(hero);
                base = match_stats_short;
                temp_a1 = base + 0x56C;
                temp_v0_5 = (u16 *) (temp_a1 + idx * 2);
                *temp_v0_5 += points;
                off = func_00512748(hero) * 2;
                tbl2 = base + 0x580;
                temp_v0_6 = (u16 *) (tbl2 + off);
                *temp_v0_6 += points;
            }
            *(u16 *) (hero + 0x406) = 0xFA;
            if ((weapon_def != NULL) && (temp_v1_3 = (s8) report[3], temp_v1_3 != -1)) {
                if ((temp_v1_3 != 1) && (slot_stats != NULL) && (slot_stats->f0 == 0) && (*(u8 *) ((u8 *) match_rules + 0x32) == 0) && (*(s32 *) (hero + 0x25CC) != 0x99)) {
                    var_v1 = 1;
                    if (target != NULL) {
                        s32 t = 1;
                        if (*(s32 *) ((u8 *) target + 0x2F14) == func_00512748(hero)) {
                            t = 0;
                        }
                        var_v1 = t;
                    }
                    if (var_v1 != 0) {
                        weapon = (s8) report[3];
                        if ((weapon > 0) && ((weapon < 0x14) || (weapon == 0xC8)) && (weapon_is_upgraded(*(s32 *) (hero + 0x26E4), weapon) == 0)) {
                            weapon_add_experience(*(void **) (hero + 0x26E4), weapon, 1);
                            if ((*(u8 *) (hero + 0x266D) != 0) && (is_online_game == 0) && (D_0021EE58 == 0)) {
                                u8 *g1;
                                s32 bit1;
                                temp_hi = (current_level - 1) % 20;
                                bit1 = 1 << temp_hi;
                                g1 = message_records;
                                if (!(*(s32 *) (g1 + 0x4A9C) & bit1) && !(*(s32 *) (g1 + 0x25A0) & bit1)) {
                                    u8 *g2;
                                    s32 bit2;
                                    if (rand_below(0x64) < 0x32) {
                                        message_request_once(0x2F56, 0x637, 2);
                                    } else {
                                        message_request_once(0x29AB, 0x322, 2);
                                    }
                                    bit2 = 1 << ((current_level - 1) % 20);
                                    g2 = message_records;
                                    *(s32 *) (g2 + 0x4A9C) |= bit2;
                                    *(s32 *) (g2 + 0x25A0) |= bit2;
                                }
                            }
                            stats = *weapon_level_stats_get(weapon, weapon_get_level(*(s32 *) (hero + 0x26E4), weapon));
                            if (weapon_get_experience(*(u8 **) (hero + 0x26E4), weapon) == stats.limit) {
                                var_a2 = 0;
                                if (*(s32 *) (hero + 0x2318) == weapon) {
                                    var_a2 = *(s32 *) (hero + 0x22F0);
                                }
                                weapon_unlock(*(s32 *) (hero + 0x26E4), weapon, var_a2);
                                weapon_set_experience(*(u8 **) (hero + 0x26E4), weapon, stats.limit);
                                if (*(u8 *) (hero + 0x266D) != 0) {
                                    hud_popup_show_text_id_ntsc(((s32 (*)(u8 *)) (*(void **) (*(u8 **) (hero + 0x14) + 0x4C)))(hero), 0x2330);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
