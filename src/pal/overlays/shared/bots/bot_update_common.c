/* cflags: -mno-split-addresses */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern u8 D_0021DEC3[];
extern s64 bot_is_dead(void *);
extern s32 bot_refresh_has_target(u8 *);
extern void bot_respawn(u8 *);
extern void bot_start_spawn_effect(void *);
extern s32 text_id_remap(s32);
extern s32 moby_change_class_level(u8 *, s32, s32);
extern void moby_apply_class_replacement_level(void *);
extern s32 moby_handle_hit(void *);
extern s32 sound_play_moby(s32, s32, void *);
extern f32 moby_motion_pick_anim_by_masks(void *);
extern s32 moby_get_motion_vars(void *);
extern void moby_set_state(void *, u8, s32);
extern void moby_update_tint(u8 *, u8 *);
extern void recent_weapons_try_add_level(u8 *, s32, s32);
extern void bot_update_target_points(u8 *);
extern void frame_queue_push_ntsc(s32);
extern void bot_start_nav_link_action(u8 *);
extern u8 moby_get_jump_state(void *);
extern s32 timer_tick_short(s16 *);

/* Update the paired objects and save the first active position. */
void bot_update_common(u8 *obj)
{
    u8 *vars = *(u8 **)(obj + 0xAC);
    if (bot_is_dead(obj)) {
        if (vars[0x458] && vars[0x45A] && bot_refresh_has_target(obj)) {
            bot_respawn(obj);
            bot_start_spawn_effect(obj);
        }
        return;
    }
    if (D_0021DEC3[0]) {
        if (*(s16 *)(obj + 0xBC) != 0x2727) {
            moby_change_class_level(obj, 0x2727, text_id_remap(*(s16 *)(obj + 0xBC)));
            moby_change_class_level(*(u8 **)(vars + 0xAC), 0x2726,
                              text_id_remap(*(s16 *)(*(u8 **)(vars + 0xAC) + 0xBC)));
        }
    } else if (*(s16 *)(obj + 0xBC) == 0x2727) {
        moby_change_class_level(obj, 0x2130, text_id_remap(*(s16 *)(obj + 0xBC)));
        moby_change_class_level(*(u8 **)(vars + 0xAC), 0x2133,
                          text_id_remap(*(s16 *)(*(u8 **)(vars + 0xAC) + 0xBC)));
        moby_apply_class_replacement_level(obj);
        moby_apply_class_replacement_level(*(u8 **)(vars + 0xAC));
    }
    if (moby_handle_hit(obj)) sound_play_moby(8, 0, obj);
    if (moby_motion_pick_anim_by_masks(obj) <= 0.0f && moby_get_motion_vars(obj) &&
        !(*(s32 *)((u8 *)moby_get_motion_vars(obj) + 4) & 0x100)) {
        moby_set_state(obj, 2, 2);
    }
    moby_update_tint(obj, NULL);
    if (*(f32 *)(vars + 0x280) < *(s32 *)(vars + 0x284) * 0.5f) {
        if (*(u16 *)(*(u8 **)(vars + 0x5F0) + 0x74) & 6) {
            *(u16 *)(*(u8 **)(vars + 0x5F0) + 0x74) &= ~6;
            *(u16 *)(*(u8 **)(vars + 0x5F0) + 0x74) |= 0x18;
        }
    }
    if (obj[0x20] == 9 || obj[0x20] == 6) *(s32 *)(vars + 0x50) &= ~8;
    else *(s32 *)(vars + 0x50) |= 8;
    recent_weapons_try_add_level(obj, 5, -1);
    bot_update_target_points(obj);
    frame_queue_push_ntsc((s32)obj);
    bot_start_nav_link_action(obj);
    vars[0x482] = 0;
    if (moby_get_jump_state(obj)) *(s16 *)(vars + 0x60E) = 0;
    else timer_tick_short((s16 *)(vars + 0x60E));
    if (!vars[0x61A] && *(s32 *)(vars + 0x140)) {
        *(vu0_q *)(vars + 0x590) = *(vu0_q *)(obj + 0x10);
        vars[0x61A] = 1;
    }
}
