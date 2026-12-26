#include "common.h"
#include "names/level_15.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 func_L00_005A00F8(void);
extern void func_L00_005B0038(void *, void *, s32);
extern void func_L00_005CBF20(s32);
extern void control_boss_switch_group(void *arg0, s32 arg1, s32 arg2);
extern void func_L15_004D74D0();
extern void control_boss_update_common(void *);
extern void control_boss_update_parts(void *);
extern void control_boss_closeup_camera(void *);
extern void control_boss_update_attacks(void *);
extern void control_boss_death_update(void *);
extern void control_boss_update_form_two(void *);
extern void beam_gun_puffs_update(void);
extern void beam_gun_sparks_update(void);
extern void spark_pool_update_all(void);
extern void control_boss_clear_preview(void *arg0, s32 arg1);
extern s32 game_state;
extern s32 game_frame_count;
extern s32 draw_callbacks_short;
s32 control_boss_light = 0;

/* Per-frame update of the level's boss: during scenes or the first 60 frames it hides the boss
   and its partner; otherwise shows them, runs the update for the current form (+0x69) and queues
   the beam and spark drawing. */
void control_boss_update(u8 *moby) {
    s32 v;

    func_L15_004D74D0();
    if (control_boss_light != 0 && moby[0x20] != 3) {
        func_L00_005CBF20(control_boss_light);
        control_boss_light = 0;
    }
    if (func_L00_005A00F8() == 0) {
        v = game_state;
        if (v != 2) {
            if (v != 1) {
                if (game_frame_count >= 0x3C) {
                    goto active;
                }
            }
        }
    }
    {
        u8 *o;

        moby[0x31] = 0;
        *(u16 *)(moby + 0x34) |= 1;
        o = *(u8 **)(moby + 0xAC);
        *(u16 *)(*(u8 **)(o + 0x104) + 0x34) |= 1;
        (*(u8 **)(o + 0x104))[0x31] = 0;
        control_boss_switch_group(moby, 0, 1);
        control_boss_update_parts(moby);
        control_boss_closeup_camera(moby);
        return;
    }

active:
    {
        u8 *o;

        moby[0x31] = 1;
        *(u16 *)(moby + 0x34) &= 0xFFFE;
        o = *(u8 **)(moby + 0xAC);
        *(u16 *)(*(u8 **)(o + 0x104) + 0x34) &= 0xFFFE;
        (*(u8 **)(o + 0x104))[0x31] = 1;
    }
    switch (moby[0x69]) {
    case 1:
        control_boss_switch_group(moby, 1, 1);
        control_boss_clear_preview(moby, 1);
    case 3:
        control_boss_update_attacks(moby);
        break;
    case 2:
        control_boss_update_form_two(moby);
        break;
    case 4:
        control_boss_death_update(moby);
        break;
    }
    control_boss_update_common(moby);
    func_L00_005B0038(&draw_callbacks_short, (void *)beam_gun_puffs_update, (s32)moby);
    func_L00_005B0038(&draw_callbacks_short, (void *)beam_gun_sparks_update, (s32)moby);
    func_L00_005B0038(&draw_callbacks_short, (void *)spark_pool_update_all, (s32)moby);
}
