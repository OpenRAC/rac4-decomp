#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

extern s32 game_settings[];
extern u8 online_session_state_pal[];
extern s8 D_L00_0023BF91[];
extern s32 game_state;
extern s32 match_setup;
s32 frame_pacing_state = 0;
s32 frame_pacing_state_frames = 0;
extern s32 is_multiplayer;
extern s32 level_frame_count;
extern s32 sce_gs_sync_v(s32);
extern void voice_headset_update_pal(void);
extern void func_00162728(void);
extern void net_voice_frame_update(void);
extern void spin_wait(s32);
extern void pad_update_all(void);
extern void pads_rumble_update(void);
extern void level_frame_update(void);
extern void scripted_scene_update_level(void);

/* Paces the end of a frame: steps a small state machine that waits for the timer, updates loading work and flips. */
void frame_end_pace_and_flip(void) {
    s32 timer = *(volatile s32 *)0x10000800;
    s32 lim;
    s32 done;

    lim = game_settings[0] == 1 ? 0x2D00 : game_settings[0] == 0 ? 0x2580 : game_settings[0] == 2 ? 0x4B00 : 0;
    if (game_settings[0] == 2) {
        frame_pacing_state = 2;
        frame_pacing_state_frames = 0;
    } else if (is_multiplayer == 1 && match_setup == 0x1E) {
        frame_pacing_state = 2;
        frame_pacing_state_frames = 0;
    } else if (frame_pacing_state == 0) {
        if (lim < timer) {
            frame_pacing_state_frames = 0;
            frame_pacing_state = 1;
        }
    } else if (frame_pacing_state == 1) {
        if (frame_pacing_state_frames >= 2) {
            frame_pacing_state_frames = 0;
            frame_pacing_state = 2;
        }
    } else if (frame_pacing_state == 2) {
        if (frame_pacing_state_frames >= 4 && !(lim < timer)) {
            frame_pacing_state_frames = 0;
            frame_pacing_state = 3;
        }
    } else if (frame_pacing_state == 3) {
        frame_pacing_state = 0;
        frame_pacing_state_frames = 0;
    }
    frame_pacing_state_frames++;
    if (frame_pacing_state == 0) {
        sce_gs_sync_v(0);
        level_frame_count++;
    } else if (frame_pacing_state == 1) {
        level_frame_count++;
    } else if (frame_pacing_state == 2) {
        done = 0;
        if (lim < timer) {
            frame_pacing_state_frames = 0;
        }
        if (game_state == 0) {
            voice_headset_update_pal();
            pad_update_all();
            if (game_settings[0] != 2) {
                if (match_setup == 0x1E) {
                    online_session_state_pal[0x1680] = 1;
                    func_00162728();
                    net_voice_frame_update();
                }
                level_frame_update();
                done = 1;
                voice_headset_update_pal();
                online_session_state_pal[0x1680] = 0;
                pads_rumble_update();
                voice_headset_update_pal();
                if (match_setup == 0x1E) {
                    s32 end = game_settings[0] != 0 ? 0x5352 : 0x456E;
                    s32 now = *(volatile s32 *)0x10000800;

                    if (now < end) {
                        s32 volume = (end - now) * 127 / 4;
                        s32 i;

                        for (i = 0; i < 4; i++) {
                            voice_headset_update_pal();
                            spin_wait(volume);
                            if (end < *(volatile s32 *)0x10000800) {
                                break;
                            }
                        }
                    }
                }
            }
        } else if (game_state == 2) {
            if (D_L00_0023BF91[0] == 0) {
                pad_update_all();
                scripted_scene_update_level();
            }
        }
        if (!done) {
            pads_rumble_update();
        }
        if (game_settings[0] == 2 && timer < (s32)((u32)lim >> 1)) {
            sce_gs_sync_v(0);
        }
        sce_gs_sync_v(0);
        level_frame_count++;
    } else if (frame_pacing_state == 3) {
        sce_gs_sync_v(0);
        sce_gs_sync_v(0);
        level_frame_count++;
    }
}
