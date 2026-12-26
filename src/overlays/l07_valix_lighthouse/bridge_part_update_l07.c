/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_07.h"
#include "names/levels.h"

typedef struct {
    s32 removed_moby_index;
    s32 first_mark_moby_index;
    s32 anchor_moby_index;
    s32 first_camera_scene;
    s32 second_camera_scene;
    f32 progress;
    f32 turn_angle;
    f32 base_yaw;
    vu0_q start_position;
    f32 f30;
    s32 sound_handle;
} BridgePartVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x6A - 0x21];
    u16 state_frames;
    u8 pad6C[0xAC - 0x6C];
    BridgePartVars *pvars;
    u8 padB0[0xF8 - 0xB0];
    f32 yaw;
    u8 padFC[4];
} Moby;

typedef struct {
    u8 pad0[0x10];
    u8 playing;
    u8 pad11[0x1C - 0x11];
    Moby *owner;
} SoundInstance;

extern s32 D_0021EA58;
extern s32 draw_callbacks;
extern Moby *moby_array;
extern void callback_list_append(void *, void (*)(Moby *), Moby *);
extern f32 angle_sub(f32, f32);
extern SoundInstance *sound_from_handle(s16);
extern void moby_delete(Moby *);
extern void moby_set_state(Moby *, s32, s32);
extern void sound_stop_handle(s32);
extern s32 sound_play_moby(s32, s32, Moby *);
extern void matrix_make_rotation_z(vu0_q *, f32);
extern s32 camera_scene_is_running(s32);
extern void bridge_part_reset(Moby *);
extern void bridge_part_draw_beams(Moby *);

/* The length of v. */
static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];
    vu0_q weight = vu0_ones();
    vu0_q sum = vu0_sum_xyz(vu0_mul(v, v), weight);

    return vu0_read_x(vu0_sqrt(sum, saved));
}

/* The length of the vector at v. */
static __inline__ f32 length_at(const vu0_q *v) { return length(*v); }
/* Whether a sound still plays for a moby. */
static __inline__ s32 is_playing(Moby *moby, s16 handle) {
    s32 playing = 0;
    SoundInstance *sound = sound_from_handle(handle);

    if (sound != 0 && moby == sound->owner) {
        playing = sound->playing != 0;
    }
    return playing;
}

/* Raises a bridge part in steps: it waits for its switch, slides from its start past two marks with a sound, turns
 * down with the part it is fixed to, and at last sinks to its place. */
void bridge_part_update_l07(Moby *moby) {
    BridgePartVars *vars = moby->pvars;

    switch (moby->state) {
    case 0:
        bridge_part_reset(moby);
        return;
    case 1:
        if (camera_scene_is_running(vars->first_camera_scene)) {
            if (vars->removed_moby_index >= 0) {
                moby_delete(&moby_array[vars->removed_moby_index]);
                vars->removed_moby_index = -1;
            }
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (moby->state_frames >= 60) {
            moby_set_state(moby, 3, -1);
        }
        break;
    case 3:
        if (moby->state_frames >= 60) {
            vars->progress = 1.0f;
            moby_set_state(moby, 4, -1);
        } else {
            vars->progress = moby->state_frames / 60.0f;
        }
        callback_list_append(&draw_callbacks, bridge_part_draw_beams, moby);
        break;
    case 4:
        if (moby->state_frames >= 31) {
            if (!is_playing(moby, vars->sound_handle)) {
                vars->sound_handle = sound_play_moby(0, 0x114, moby);
            }
            if (vars->progress < 2.0f) {
                Moby *to = &moby_array[vars->first_mark_moby_index];
                vu0_q way = vu0_sub_xyz(to->position, vars->start_position);
                f32 left = 2.0f - vars->progress;
                f32 far = length(way);

                if (left * far < 7.0f) {
                    vars->progress = 2.0f;
                } else {
                    vars->progress += 7.0f / far;
                }
                moby->position = vu0_add_xyz(vu0_scale_xyz(way, vu0_float_x(vars->progress - 1.0f)), vars->start_position);
            } else if (vars->progress < 3.0f) {
                Moby *from = &moby_array[vars->first_mark_moby_index];
                Moby *to = &moby_array[vars->anchor_moby_index];
                vu0_q way = vu0_sub_xyz(to->position, from->position);
                f32 left = 3.0f - vars->progress;
                f32 far = length(way);

                if (left * far < 7.0f) {
                    vars->progress = 3.0f;
                } else {
                    vars->progress += 7.0f / far;
                }
                moby->position = vu0_add_xyz(vu0_scale_xyz(way, vu0_float_x(vars->progress - 2.0f)), from->position);
            } else {
f32 reach = vars->f30 + 1.0f;
                Moby *from = &moby_array[vars->anchor_moby_index];
                vu0_q turn[3];
                vu0_q way;
                f32 left, far;
                left = 4.0f - vars->progress;
                way = vu0_sub_xyz(vars->start_position, from->position);
                way = vu0_scale_xyz(way, vu0_float_x(reach));
                far = length_at(&way);
                if (left * far < 7.0f) {
                    sound_stop_handle(vars->sound_handle);
                    vars->sound_handle = -1;
                    vars->progress = 4.0f;
                    moby_set_state(moby, 5, -1);
                } else {
                    vars->progress += 7.0f / far;
                }
                matrix_make_rotation_z(turn, -0.34906584f);
                way = vu0_turn_xyz(way, turn);
                moby->position = vu0_add_xyz(vu0_scale_xyz(way, vu0_float_x(vars->progress - 3.0f)), from->position);
            }
        }
        callback_list_append(&draw_callbacks, bridge_part_draw_beams, moby);
        break;
    case 5:
        if (camera_scene_is_running(vars->second_camera_scene)) {
            moby_set_state(moby, 6, -1);
        }
        callback_list_append(&draw_callbacks, bridge_part_draw_beams, moby);
        break;
    case 6:
        if (moby->state_frames >= 60) {
            vars->f30 = 0.0f;
            moby_set_state(moby, 7, -1);
        }
        { Moby *base = &moby_array[vars->anchor_moby_index]; moby->position = base->position; }
        callback_list_append(&draw_callbacks, bridge_part_draw_beams, moby);
        break;
    case 7: {
        Moby *base;

        if (moby->state_frames == 210) {
            sound_play_moby(1, 0x110, moby);
        }
        vars->turn_angle -= 0.0008726647f;
        if (vars->turn_angle < -0.34906584f) {
            vars->turn_angle = -0.34906584f;
            moby_set_state(moby, 8, -1);
        }
        base = &moby_array[vars->anchor_moby_index];
        base->yaw = angle_sub(vars->base_yaw, vars->turn_angle);
        moby->position = vu0_add_xyz(vu0_scale_xyz(vu0_sub_xyz(vars->start_position, base->position), vu0_float_x(vars->turn_angle / -0.34906584f)), base->position);
        callback_list_append(&draw_callbacks, bridge_part_draw_beams, moby);
        break;
    }
    case 8:
        if (moby->state_frames == 60) {
            sound_play_moby(2, 0x110, moby);
        }
        if (moby->state_frames >= 61) {
            f32 now = vars->progress;
            f32 left = 5.0f - now;
            f32 height = 1000.0f;

            if (D_0021EA58 == 3) {
                height = 2000.0f;
            }
            if (left * height < 10.0f) {
                vars->progress = 5.0f;
                moby_set_state(moby, 9, -1);
            } else {
                vars->progress = now + 10.0f / height;
            }
            moby->position = vars->start_position;
            moby->position = vu0_add_z(moby->position, vu0_float_x((vars->progress - 4.0f) * height));
        }
        callback_list_append(&draw_callbacks, bridge_part_draw_beams, moby);
        break;
    case 9:
        callback_list_append(&draw_callbacks, bridge_part_draw_beams, moby);
        break;
    case 10:
        callback_list_append(&draw_callbacks, bridge_part_draw_beams, moby);
        break;
    }
    moby->state_frames++;
}
