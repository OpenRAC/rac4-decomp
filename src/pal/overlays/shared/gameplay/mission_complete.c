#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct E12 {
    u8 pad0[8];
    u8 flags;
    u8 pad9[3];
} E12;

typedef struct Row {
    E12 e[64];
    u8 pad300[4];
} Row;

typedef struct MessageRecord {
    u16 count;
    u16 pad2;
    u32 unk4;
    u32 level_mask;
} MessageRecord;

typedef struct Slot {
    u8 pad0[0x1B];
    u8 x1B;
} Slot;

extern s32 current_level;
s32 current_mission = 0;
s32 challenge_fail_count = 0;
u8 mission_just_first_completed = 0;
extern s32 game_difficulty;
extern u32 play_time_frames;
extern s32 current_zone_index[];
extern u8 *hero_pointers[10];
extern Row level_progress[];
extern MessageRecord message_records[];

extern void mission_listener_list_clear(void);
extern void mission_listener_list_collect(void);
extern void func_L01_0058A070(void);
extern void mission_grant_rewards(void);
extern void hero_remove_withheld_weapons_pal(u8 *);
extern void weapon_withheld_list_clear(u8 *);
extern void *local_hero_get_pal(s32);
extern void heroes_equip_distinct_weapons(void *);
extern Slot *mission_get_record(s32);
extern void heroes_refill_weapon_ammo(void);
extern void heroes_add_owned_weapons_to_recent(void);
extern s32 mission_run_exit_action(void);
extern void mission_results_collect_stats(void);
extern void message_records_clear_recent(void);
extern s32 memcard_request_autosave(s32, s32);
extern void func_L00_0063AB70();
extern s32 message_request_pal(s16, s16, s16, s32, f32, f32, f32, f32);
extern void overlay_open_with_callback(s32, s32, void (*)());
extern void difficulty_lower_callback();
extern void sound_set_reverb_level(s32, s32, s32, s32, s32);

/* Finishes the current mission: resets state, restores the heroes, marks it completed in the
   level progress, saves, and after every sixth try offers a lower difficulty. Returns the result
   of the completion action. */
s32 mission_complete(void)
{
    u8 *p;
    s32 i;
    s32 result;
    E12 *progress;
    MessageRecord *message;
    u32 v;
    s32 n;

    mission_listener_list_clear();
    mission_listener_list_collect();
    func_L01_0058A070();
    mission_grant_rewards();
    if (current_level == 1 || current_level == 0x15) {
        for (i = 0, p = hero_pointers[0]; i < 10; p = hero_pointers[++i]) {
            if (p != NULL) {
                hero_remove_withheld_weapons_pal(p);
                weapon_withheld_list_clear(p);
                *(f32 *)(p + 0x2E20) = *(f32 *)(p + 0x2F24);
            }
        }
        heroes_equip_distinct_weapons(local_hero_get_pal(0));
    }
    if (mission_get_record(current_mission)->x1B != 0) {
        heroes_refill_weapon_ammo();
    }
    heroes_add_owned_weapons_to_recent();
    result = mission_run_exit_action();
    progress = (E12 *)((u8 *)level_progress + (current_mission * 12 + (current_level - 1) % 20 * 0x304));
    n = 2;
    if (!((progress->flags >> n) & 1)) {
        mission_just_first_completed = 1;
    }
    progress->flags |= 4;
    mission_results_collect_stats();
    message_records_clear_recent();
    memcard_request_autosave(0, -1);
    func_L00_0063AB70(current_level, current_zone_index[0]);
    if (challenge_fail_count > 0 && challenge_fail_count % 6 == 0 && game_difficulty > 0) {
        if (!(message_records[1583].level_mask & (1 << ((current_level - 1) % 20)))) {
            message_request_pal(0x2F4D, 0x62F, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
        } else if (!(message_records[714].level_mask & (1 << ((current_level - 1) % 20)))) {
            overlay_open_with_callback(0x329E, 3, difficulty_lower_callback);
            message = &message_records[714];
            if (message->count <= 0xFFFE) {
                message->count++;
            }
            v = play_time_frames;
            if (message->unk4 < v) {
                message->unk4 = v;
            }
            message->level_mask = message->level_mask | (1 << ((current_level - 1) % 20)) | 0x80000000;
        }
    }
    sound_set_reverb_level(0, 0, 0, 0, 0);
    return result;
}
