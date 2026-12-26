/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    vu0_q place;
    vu0_q position;
    u8 pad20[0x14];
    u16 flags;
    u8 pad36[0xE];
    f32 frame;
    u8 pad48[0xE];
    u8 bounds_anim_id;
    u8 pad57[0xF];
    u8 f66;
    u8 pad67[0xF];
    u8 f76;
    u8 pad77[0x35];
    vu0_q *path;
    u8 padB0[4];
    s16 fB4;
    u8 padB6[0xA];
    vu0_q matrix[3];
    vu0_q last;
} Moby;

typedef struct {
    u8 pad0[0x30];
    vu0_q matrix[4];
    s32 f70;
    s32 frame;
    s32 time;
    s32 part;
    s16 length;
    s16 f82;
    s16 count;
    s16 f86;
    s16 cue;
    u8 pad8A[6];
    s8 done;
    u8 pad91[0x15F];
    Moby *moby[1];
} Scene;

typedef struct {
    u8 pad0[0x1A4];
    s32 buttons;
} Pad;

typedef struct {
    u8 pad0[0x2F00];
    Pad *pad;
} Player;

extern Scene D_00237100;
extern u8 scripted_scene_popup_queue[];
extern f32 D_002212D0;
extern s32 level_speech_stream;
extern u32 D_0021F3D4;
extern s32 cutscene_skip_flags;
extern Player *hero_by_player[];
extern Pad *first_player_pad;
extern s32 game_settings[];
extern f32 frame_delta_seconds;
extern s32 *hero_count_ptr;
extern void popup_queue_flush(void *);
extern s32 popup_queue_show_next_pal(void *);
extern void game_state_request_previous(s32, s32);
extern void scene_callbacks_reset(void);
extern void scene_screen_refresh(void);
extern void moby_update_all_by_order(void);
extern void sound_instances_update(void);
extern void deferred_callbacks_run_pal(void);
extern void heroes_update_all_pal(void);
extern void particle_update_all(void);
extern f32 math_approach(f32 *, f32, f32);
extern s32 voice_stream_start(s32 *, u32);
extern void disc_read_wait(s32);
extern void level_header_load(void);
extern s32 level_chunk_read_file(s32);
extern s32 scripted_scene_apply_camera_key(void);
extern void moby_update_pose_pal(Moby *);
extern void moby_update_bounds(Moby *);
extern void moby_update_ground_shadow(Moby *);
extern void scripted_scene_update_moby_effects(void);
extern void sound_update(void);
extern void disc_read_update(f32);
extern void point_lights_update(void);
extern void shadow_offset_update(void);
extern void play_time_tick_with_pad_idle(void);
extern s32 ui_player_get_mode(s32);
extern s32 func_004985D0(s32);
extern void func_L00_006212B0(void);
extern void gui_update(s32);

#define MIN(a, b) ((a) < (b) ? (a) : (b))

static __inline__ void copy_axes(vu0_q *out, const vu0_q *in) {
    out[0] = in[0];
    out[1] = in[1];
    out[2] = in[2];
}

/* A point turned by the axes of a matrix and moved by its place. */
static __inline__ void to_world(vu0_q *v, const vu0_q *m) {
    *v = vu0_turn(*v, m);
    *v = vu0_add_xyz(*v, m[3]);
}

/* The length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

/* One frame of a scene: runs the updates that go on meanwhile, ends the scene when it is over or a player presses the button for
 * it, and else puts each moby of the scene on its path. A moby's place moves over from its last one in the first 16 frames of a
 * part. */
void scripted_scene_update_level(void) {
    s32 skip, over, ready;

    if (D_00237100.done) {
        return;
    }
    if (D_00237100.length == 0) {
        popup_queue_flush(scripted_scene_popup_queue);
        D_00237100.done = 1;
        game_state_request_previous(0, 0);
        return;
    }
    if (D_00237100.length < D_00237100.frame + 15) {
        s32 start = D_00237100.length - 15;

        D_002212D0 = (D_00237100.frame - start) * 0.06666667f;
    }
    scene_callbacks_reset();
    scene_screen_refresh();
    moby_update_all_by_order();
    sound_instances_update();
    deferred_callbacks_run_pal();
    heroes_update_all_pal();
    particle_update_all();
    D_00237100.time++;
    D_00237100.frame++;
    if (D_00237100.frame < 25) {
        math_approach(&D_002212D0, 0.0f, 0.048000004f);
        D_002212D0 = MIN(D_002212D0, 1.0f);
    }
    if (D_00237100.frame >= D_00237100.cue) {
        voice_stream_start(&level_speech_stream, D_0021F3D4);
    }
    skip = 0;
    over = D_00237100.frame >= D_00237100.length;
    if (D_00237100.frame >= 15 && D_002212D0 == 0.0f) {
        s32 flags = cutscene_skip_flags;
        s32 found = 0;
        s32 buttons = 0;
        s32 i;
        Player *player;

        for (i = 0, player = hero_by_player[0]; i < 10; player = hero_by_player[++i]) {
            if (player && player->pad) {
                buttons |= player->pad->buttons;
                found = 1;
            }
        }
        if (!found) {
            buttons |= first_player_pad->buttons;
        }
        if (flags & 0x80) {
            skip = 0;
        } else if ((flags & ~0xC0) == 2) {
            skip = 0;
        } else {
            s32 pressed = buttons & 0x800;

            skip = pressed != 0;
        }
    }
    if (skip) {
        cutscene_skip_flags &= ~0x80;
        scripted_scene_popup_queue[0x64] = 1;
        popup_queue_flush(scripted_scene_popup_queue);
        D_00237100.done = 1;
        game_state_request_previous(0, 0);
    } else if (over) {
        D_00237100.done = 1;
        cutscene_skip_flags &= ~0x80;
        if (popup_queue_show_next_pal(scripted_scene_popup_queue) == 0) {
            game_state_request_previous(0, 0);
        }
    } else {
        s32 limit = 96;
        s32 half, i;

        if (game_settings[0]) {
            limit = 80;
        }
        if (D_00237100.time >= limit) {
            D_00237100.part++;
            disc_read_wait(1);
            level_header_load();
            level_chunk_read_file(D_00237100.part + 1);
        }
        half = scripted_scene_apply_camera_key();
        for (i = 0; i < D_00237100.count; i++) {
            Moby *moby = D_00237100.moby[i];
            f32 part;
            s32 step;

            moby->frame = D_00237100.time * 0.5f;
            if (half && (D_00237100.time & 1) && moby->fB4 == 0) {
                moby->frame += 0.5f;
            }
            moby_update_pose_pal(moby);
            step = D_00237100.time >> 1;
            part = moby->frame - step;
            moby->position = vu0_add_xyz(vu0_scale_xyz(moby->path[step], vu0_float_x(1.0f - part)), vu0_scale_xyz(moby->path[step + 1], vu0_float_x(part)));
            to_world(&moby->position, D_00237100.matrix);
            copy_axes(moby->matrix, D_00237100.matrix);
            moby->bounds_anim_id = 0xFF;
            moby->flags |= 0x100;
            moby_update_bounds(moby);
            if (moby->f66) {
                if (D_00237100.part != 0 && D_00237100.time < 16) {
                    f32 distance = length_of(vu0_sub_xyz(moby->place, moby->last));

                    if (distance < 20.0f) {
                        f32 share = D_00237100.time * 0.0625f;

                        moby->place = vu0_lerp_xyz(moby->last, moby->place, vu0_float_x(share));
                        ((f32 *)&moby->place)[3] += distance * (1.0f - share);
                    }
                } else {
                    moby->last = moby->place;
                    moby->flags |= 0x100;
                }
            }
            if (moby->f76) {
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
    ready = 1;
    if (ui_player_get_mode(0) != 3 && func_004985D0(0) != 3) {
        ready = 0;
    }
    if (ready) {
        s32 i;

        func_L00_006212B0();
        for (i = 0; i < *hero_count_ptr; i++) {
            gui_update(i);
        }
        gui_update(4);
    }
}
