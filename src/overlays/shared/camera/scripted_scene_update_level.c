/* cflags: -O2 -G8 -fopt-stack -ffast-math -mvu0-use-vf0-vf3 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    vu0_q keys[1];
} Keys;

struct ScriptedScene {
    char pad0[0x30];
    vu0_q m[3];
    vu0_q pos;
    s32 f70;
    s32 frame;
    s32 chunk_frame;
    s32 chunk_index;
    s16 f80;
    s16 pad82;
    s16 moby_count;
    s16 pad86;
    s16 frame_count;
    char pad8A[6];
    s8 ending;
    char pad91[0x15F];
    u8 *mobys[1];
};
extern struct ScriptedScene scripted_scene;
extern s8 scripted_scene_popup_queue[];
extern s32 cutscene_skip_flags;
extern f32 view_black_fade;
extern s32 level_speech_stream[2];
s32 scripted_scene_sound_handle = 0xffffffff;
extern u8 *hero_by_player[];
extern u8 *first_player_pad;
extern s32 game_settings[];
extern f32 frame_delta_seconds;
extern s32 *hero_count_ptr;

extern void popup_queue_flush(s8 *);
extern s32 popup_queue_show_next(s8 *);
extern void game_state_request_previous(s32, s32);
extern void scene_callbacks_reset(void);
extern void scene_screen_refresh(void);
extern void moby_update_all_by_order(void);
extern void sound_instances_update(void);
extern void deferred_callbacks_run(void);
extern void heroes_update_all(void);
extern void particle_update_all(void);
extern f32 math_approach(f32 *, f32, f32);
extern s32 voice_stream_start(void *, s32);
extern void disc_read_wait(s32);
extern void disc_read_update(f32);
extern void level_header_load(void);
extern void level_chunk_read_file(s32);
extern s32 scripted_scene_apply_camera_key(void);
extern void moby_update_pose(void *);
extern void moby_update_bounds(void *);
extern void moby_update_ground_shadow(void *);
extern void scripted_scene_update_moby_effects(void);
extern void sound_update(void);
extern void point_lights_update(void);
extern void shadow_offset_update(void);
extern void play_time_tick_with_pad_idle(void);
extern s32 ui_player_get_mode(s32);
extern s32 func_L00_0061F240(s32);
extern void gui_manager_update_sources_level(void);
extern void gui_update(s32);

/* The distance between two points. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    a = vu0_sub_xyz(a, b);
    return vu0_read_x(vu0_sqrt(vu0_reduce_xyz(vu0_square(a), vu0_ones()), saved));
}

static __inline__ void copy_rows(vu0_q *to, const vu0_q *from) {
    to[0] = from[0];
    to[1] = from[1];
    to[2] = from[2];
}

/* Turns a point by a matrix in place and adds its last row. */
static __inline__ void transform(vu0_q *v, const vu0_q *m) {
    *v = vu0_turn(*v, m);
    *v = vu0_add_xyz(*v, m[3]);
}

/* Puts an actor between two keys of its path and gives it the scene's matrix. */
static __inline__ void pose(u8 *moby) {
    s32 key = scripted_scene.chunk_frame >> 1;
    f32 t = *(f32 *)(moby + 0x44) - (f32)key;
    vu0_q *keys = (vu0_q *)(key * 16 + *(s32 *)(moby + 0xAC));

    *(vu0_q *)(moby + 0x10) = vu0_add_xyz(vu0_scale_xyz(keys[0], vu0_float_x(1.0f - t)), vu0_scale_xyz(keys[1], vu0_float_x(t)));
    transform((vu0_q *)(moby + 0x10), scripted_scene.m);
    copy_rows((vu0_q *)(moby + 0xC0), scripted_scene.m);
}

/* Runs one frame of an in-engine cutscene: advances the frame counters and fade, streams the
   next animation chunk, poses the scene mobys and lets a button press skip the scene. */
void scripted_scene_update_level(void) {
    s32 skip;
    s32 ended;
    s32 camera_cut;
    s32 i;
    s32 chunk_frames;

    if (scripted_scene.ending != 0) {
        return;
    }
    if (scripted_scene.f80 == 0) {
        popup_queue_flush(scripted_scene_popup_queue);
        scripted_scene.ending = 1;
        game_state_request_previous(0, 0);
        return;
    }
    if (scripted_scene.f80 < scripted_scene.frame + 15) {
        s32 k = scripted_scene.f80 - 15;
        view_black_fade = (f32)(scripted_scene.frame - k) * 0.06666667f;
    }
    scene_callbacks_reset();
    scene_screen_refresh();
    moby_update_all_by_order();
    sound_instances_update();
    deferred_callbacks_run();
    heroes_update_all();
    particle_update_all();
    scripted_scene.chunk_frame++;
    scripted_scene.frame++;
    if (scripted_scene.frame < 30) {
        math_approach(&view_black_fade, 0.0f, 0.040000003f);
        view_black_fade = view_black_fade < 1.0f ? view_black_fade : 1.0f;
    }
    if (scripted_scene.frame >= scripted_scene.frame_count) {
        voice_stream_start(level_speech_stream, scripted_scene_sound_handle);
    }
    skip = 0;
    ended = scripted_scene.frame >= scripted_scene.f80;
    if (scripted_scene.frame >= 18 && view_black_fade == 0.0f) {
        s32 flags = cutscene_skip_flags;
        u8 *pad;
        s32 found = 0;
        s32 pressed;
        s32 n;
        u8 *player;

        pressed = 0;
        for (n = 0, player = hero_by_player[0]; n < 10; n++, player = hero_by_player[n]) {
            if (player != 0) {
                pad = *(u8 **)(player + 0x2F00);
                if (pad != 0) {
                    found = 1;
                    pressed |= *(s32 *)(pad + 0x1A4);
                }
            }
        }
        if (!found) {
            pressed |= *(s32 *)(first_player_pad + 0x1A4);
        }
        if (flags & 0x80) {
            skip = 0;
        } else {
            if ((flags & ~0xC0) == 2) {
                skip = 0;
            } else {
                s32 start = pressed & 0x800;

                skip = start != 0;
            }
        }
    }
    if (skip) {
        cutscene_skip_flags &= ~0x80;
        scripted_scene_popup_queue[0x64] = 1;
        popup_queue_flush(scripted_scene_popup_queue);
        scripted_scene.ending = 1;
        game_state_request_previous(0, 0);
    } else if (ended) {
        cutscene_skip_flags &= ~0x80;
        scripted_scene.ending = 1;
        if (popup_queue_show_next(scripted_scene_popup_queue) == 0) {
            game_state_request_previous(0, 0);
        }
    } else {
        chunk_frames = 0x60;
        if (game_settings[0]) {
            chunk_frames = 0x50;
        }
        if (scripted_scene.chunk_frame >= chunk_frames) {
            scripted_scene.chunk_index++;
            disc_read_wait(1);
            level_header_load();
            level_chunk_read_file(scripted_scene.chunk_index + 1);
        }
        camera_cut = scripted_scene_apply_camera_key();
        for (i = 0; i < scripted_scene.moby_count; i++) {
            struct ScriptedScene *scene = &scripted_scene;
            u8 *moby = scene->mobys[i];

            *(f32 *)(moby + 0x44) = (f32)scene->chunk_frame * 0.5f;
            if (camera_cut != 0 && (scene->chunk_frame & 1) && *(s16 *)(moby + 0xB4) == 0) {
                *(f32 *)(moby + 0x44) += 0.5f;
            }
            moby_update_pose(moby);
            pose(moby);
            *(u8 *)(moby + 0x56) = 0xFF;
            *(u16 *)(moby + 0x34) |= 0x100;
            moby_update_bounds(moby);
            if (*(u8 *)(moby + 0x66)) {
                if (scripted_scene.chunk_index != 0 && scripted_scene.chunk_frame < 16) {
                    f32 d = distance(*(vu0_q *)moby, *(vu0_q *)(moby + 0xF0));

                    if (d < 20.0f) {
                        f32 s = (f32)scene->chunk_frame * 0.0625f;

                        *(vu0_q *)moby = vu0_lerp_xyz(*(vu0_q *)(moby + 0xF0), *(vu0_q *)moby, vu0_float_x(s));
                        *(f32 *)(moby + 0xC) += d * (1.0f - s);
                    }
                } else {
                    *(vu0_q *)(moby + 0xF0) = *(vu0_q *)moby;
                    *(u16 *)(moby + 0x34) |= 0x100;
                }
            }
            if (*(u8 *)(moby + 0x76)) {
                moby_update_ground_shadow(moby);
            }
        }
    }
    scripted_scene_update_moby_effects();
    sound_update();
    disc_read_update(frame_delta_seconds);
    point_lights_update();
    shadow_offset_update();
    play_time_tick_with_pad_idle();
    {
        s32 update_gui = 1;
        s32 k;

        if (ui_player_get_mode(0) != 3) {
            if (func_L00_0061F240(0) != 3) {
                update_gui = 0;
            }
        }
        if (update_gui) {
            gui_manager_update_sources_level();
            for (k = 0; k < *hero_count_ptr; k++) {
                gui_update(k);
            }
            gui_update(4);
        }
    }
}
