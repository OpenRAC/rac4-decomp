#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern void *func_L00_005DEBD0(s32, s32, s32);
extern void func_L00_0061F798(s32, s32);
extern void camera_scene_start(s32);
extern s32 mission_get_record();
extern s32 mission_exit_needs_transition(void);
extern s32 current_level;
extern u8 level_progress_short[];
s32 current_mission = 0;
extern s32 multiplayer_match_mode;
extern s32 coop_campaign_active;
extern u8 *moby_array;

typedef struct {
    s32 f0;
    s32 screen_id;
    s32 moby_index;
} MissionRecord;

typedef struct {
    s32 f0;
    s32 (*callback)(u8 *);
} Type2;

/* Runs the current mission's exit action unless the mission is already completed: shows the
   screen for the record's +4 id, or switches on the record's moby when its class allows. Returns
   1 when something was run. */
s32 mission_run_exit_action(void) {
    MissionRecord *record;
    Type2 *switch_table;
    Type2 *value_table;
    Type2 *r2;
    s32 screen_id;
    u8 *moby;
    u8 *s;
    s32 slot;
    s32 flags = level_progress_short[current_mission * 12 + ((current_level - 1) % 20) * 0x304 + 8];

    if ((flags >> 2) & 1) return 0;
    if ((current_level == 1 || current_level == 0x15) && current_mission == 1) return 0;
    slot = current_mission;
    record = (MissionRecord *)mission_get_record(slot);
    if (record == 0) goto L00586734;
    screen_id = record->screen_id;
    if (screen_id != -1) {
        if (multiplayer_match_mode == 0 && (u32)coop_campaign_active < 2 && mission_exit_needs_transition()) {
            func_L00_0061F798(0, 3);
        }
        camera_scene_start(screen_id);
        return 1;
    }
    {
        s32 moby_index = record->moby_index;
        if (moby_index == screen_id) goto L00586734;
        moby = moby_array + moby_index * 0x100;
    }
    switch_table = func_L00_005DEBD0(*(s16 *)(moby + 0xBC), 0x13, 0xC);
    value_table = func_L00_005DEBD0(*(s16 *)(moby + 0xBC), 0x14, 8);
    if (switch_table == 0) goto L00586734;
    if (switch_table->callback == 0) return 0;
    if (value_table == 0) return 0;
    if (value_table->callback == 0) return 0;
    if (value_table->callback(moby) != 0) return 0;
    r2 = 0;
    if (*(s16 *)(moby + 0xBC) == 0xF6E) {
        r2 = func_L00_005DEBD0(0xF6E, 0, 8);
    }
    s = *(u8 **)(moby + 0xAC);
    if (r2 != 0 && r2->callback != 0 && !r2->callback(moby)) return 0;
    if (multiplayer_match_mode == 0 && (u32)coop_campaign_active < 2 && *(s32 *)(s + 0x6C) != 0xA0 && mission_exit_needs_transition()) {
        func_L00_0061F798(0, 3);
    }
    switch_table->callback(moby);
    return 1;
L00586734:
    return 0;
}
