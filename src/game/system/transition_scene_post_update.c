#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 pad0[0x69];
    u8 alpha;
} Moby;

typedef struct {
    u8 pad0[0x74];
    s32 elapsed_frames;
    u8 pad78[0x80 - 0x78];
    s16 frame_count;
    u8 pad82[0x1F0 - 0x82];
    Moby *mobys;
} LevelLoadState;

typedef struct {
    u8 pad0[0x50];
    u8 advance_done;
    u8 is_ending;
} MessageScreen;

typedef struct {
    u8 f0;
    u8 flags;
    u8 pad2[5];
    u8 alpha;
    u8 pad8[0x38];
} Particle;

extern LevelLoadState level_load_state;
extern MessageScreen message_screen;
extern s32 transition_scene_sound_bank_ids[];
extern u32 particle_pool;
extern s32 D_002214E8;

extern void transition_scene_free_mobys(void);
extern s32 transition_scene_pick_random(void);
extern void transition_scene_switch(s32 a0);
extern s32 transition_scene_get_end_count(void);
extern void particle_list_reset(void);
extern void screen_fade_update(s32 a0, s32 a1, s32 a2, s32 a3);
extern void pending_tip_show(void);
extern void scene_for_each_moby(void *a0);
extern void transition_scene_install_particle_updates(void);
extern void transition_scene_moby_setup(void);

/* Handles what follows a frame of the transition scene: when it has ended, frees it and starts
   the next one, then sets the screen fade and, in the final scene, dims the particles with the
   first object. */
void transition_scene_post_update(s32 allow_final)
{
    s32 header_index;
    s32 alpha_scale;
    u32 p;
    u32 base;
    u32 end;

    if (message_screen.advance_done != 0) {
        transition_scene_free_mobys();
        if (transition_scene_get_end_count() == 1) {
            pending_tip_show();
        }
        if (message_screen.is_ending == 0) {
            if (transition_scene_get_end_count() > 0 && allow_final != 0) {
                message_screen.is_ending = 1;
                header_index = transition_scene_sound_bank_ids[0];
            } else {
                header_index = transition_scene_pick_random();
            }
            transition_scene_switch(header_index);
            scene_for_each_moby(transition_scene_moby_setup);
            particle_list_reset();
            transition_scene_install_particle_updates();
        }
    }
    if (message_screen.is_ending != 0) {
        screen_fade_update(level_load_state.elapsed_frames, level_load_state.frame_count + 1, 15, 0);
    } else {
        screen_fade_update(level_load_state.elapsed_frames, level_load_state.frame_count, 15, 15);
    }
    if (message_screen.is_ending != 0) {
        alpha_scale = 0;
        if (level_load_state.mobys != NULL) {
            alpha_scale = 0x80 - level_load_state.mobys->alpha;
        }
        base = particle_pool;
        end = base + (D_002214E8 << 6) + 0x40;
        for (p = base; p < end; p += 0x40) {
            if (!(((u8 *)p)[1] & 0x80)) {
                ((u8 *)p)[7] = (((u8 *)p)[7] * alpha_scale) >> 7;
            }
        }
    }
}
