#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern u8 message_screen[];
typedef struct {
    u8 pad0[0x74];
    s32 x74;
    u8 pad78[8];
    s16 x80;
    u8 pad82[0x16E];
    u8 *x1F0;
} Hud;

extern Hud level_load_state;
extern s32 transition_scene_sound_bank_ids[];
extern u8 *particle_pool;
extern s32 D_002215E8;
extern void transition_scene_free_mobys(void);
extern s32 transition_scene_get_end_count(void);
extern void pending_tip_show(void);
extern s32 transition_scene_pick_random(void);
extern void transition_scene_switch(s32);
extern void transition_scene_moby_setup(void);
extern void scene_for_each_moby(void (*)(void));
extern void particle_list_reset(void);
extern void transition_scene_install_particle_updates(void);
extern void screen_fade_update(s32, s32, s32, s32);

// If the byte at `message_screen`+0x50 is set, runs a setup sequence once (until
// +0x51 is set); calls `screen_fade_update` with values from `level_load_state` and, when +0x51 is
// set, scales byte 7 of each 0x40-byte entry of `particle_pool` by 0x80 - [[`level_load_state`+0x1F0]+0x69].
void transition_scene_post_update(s32 arg) {
    s32 v;
    s32 a;
    u8 *q;
    u8 *end;

    if (message_screen[0x50] != 0) {
        transition_scene_free_mobys();
        if (transition_scene_get_end_count() == 1) {
            pending_tip_show();
        }
        if (message_screen[0x51] == 0) {
            if (transition_scene_get_end_count() > 0 && arg != 0) {
                message_screen[0x51] = 1;
                v = transition_scene_sound_bank_ids[0];
            } else {
                v = transition_scene_pick_random();
            }
            transition_scene_switch(v);
            scene_for_each_moby(transition_scene_moby_setup);
            particle_list_reset();
            transition_scene_install_particle_updates();
        }
    }
    if (message_screen[0x51] != 0) {
        screen_fade_update(level_load_state.x74, level_load_state.x80 + 1, 12, 0);
    } else {
        screen_fade_update(level_load_state.x74, level_load_state.x80, 12, 12);
    }
    if (message_screen[0x51] != 0) {
        a = 0;
        if (level_load_state.x1F0 != NULL) {
            a = 0x80 - level_load_state.x1F0[0x69];
        }
        end = particle_pool + D_002215E8 * 0x40 + 0x40;
        for (q = particle_pool; q < end; q += 0x40) {
            if (!(q[1] & 0x80)) {
                q[7] = (q[7] * a) >> 7;
            }
        }
    }
}
