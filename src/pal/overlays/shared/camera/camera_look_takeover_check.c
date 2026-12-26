/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    vu0_q f0;
    u8 pad10[0x6C];
    u8 f7C;
    u8 pad7D[0x7];
    s16 settings_index;
    s16 kind;
    u8 pad88[0xC];
    s32 player_index;
} Camera;

typedef struct {
    u8 pad00[0xC0];
    vu0_q fC0;
} Moby;

typedef struct {
    u8 pad00[0x40];
    vu0_q f40;
    u8 pad50[0x8];
    f32 f58;
    u8 pad5C[0x94];
    Moby *fF0;
    u8 padF4[0x8];
    s32 fFC;
} Hero;

typedef struct {
    u8 pad00[0x50];
    Camera *camera;
    Camera *f54;
    u8 pad58[0x38];
    vu0_q f90;
    u8 padA0[0xB0];
    Hero f150;
    u8 pad250[0x220];
} Player;

typedef struct {
    u8 pad00[0x20];
    s16 held_frames[4];
    s16 holding[4];
    s16 f30[4];
    u8 pad38[0x4];
    u8 takeover_done[4];
} LookCameraVars;

typedef struct {
    u8 pad00[0x1C];
    LookCameraVars *vars;
} CameraSettings;

typedef struct {
    u16 use_count;
    u32 last_use_time;
    u32 level_mask;
} CameraUseRecord;

typedef struct {
    u8 pad00[0x9C];
    CameraUseRecord look_camera_usage;
} GameRecords;

typedef struct {
    u8 pad00[0x18];
    s32 flags;
} CollisionHit;

extern Player mp_players_pal[];
s32 camera_look_block_flags[2] = { 0 };
extern CameraSettings *D_L01_00222A90;
extern GameRecords player_action_records;
extern u32 play_time_frames;
extern s32 current_level;

CollisionHit *camera_volume_find_at_point(vu0_q, f32);
void camera_follow_steer_to_direction(s32, vu0_q *, f32, f32);
f32 fast_asin(f32);
void camera_reset(s32, s32);
s32 timer_tick_short(s16 *);

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;
    vu0_q sum = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);

    saved[0] = sum;
    return vu0_read_x(sum);
}

static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc), saved));
}

/* The direction of an angle on the ground, w kept. */
static __inline__ void flat_direction(vu0_q *direction, f32 angle) {
    f32 pair[2];
    s32 vf15;

    vu0_sin_cos(angle, pair, vf15);
    *direction = vu0_set_xyz(*direction, vu0_pack(vu0_pair_floats(pair[1], pair[0]), vu0_pair_const(0, 0)));
}

/* Decides whether the look camera takes over and returns 1 when it does. While the look is held the camera turns to where the
 * player faces and it takes over after seven frames (at once next to a camera of kind 32); after the release it goes on
 * turning for up to 25 frames, or is reset when it faces 80 degrees or more away from the player. ahead and facing are read
 * before they are set, as on the disc: only their w is left. */
s32 camera_look_takeover_check(Camera *camera, Camera *active_camera) {
    vu0_q ahead, facing;
    Player *player = &mp_players_pal[camera->player_index];
    s32 *blocked = &camera_look_block_flags[camera->player_index];
    LookCameraVars *vars = D_L01_00222A90[camera->settings_index].vars;
    Hero *hero = &player->f150;

    if (*blocked != 0) {
        *blocked = 0;
        return 0;
    }
    *blocked = 0;
    if (hero->fFC == camera->kind || hero->fFC == 0x51) {
        Camera *current = player->camera;

        if ((active_camera->kind == 0x20 || active_camera->kind == 0 || active_camera->kind == 10 || active_camera->kind == 14 || active_camera->kind == 2)
            && (active_camera->kind == 0x20 || current->kind == 0 || current->kind == 10 || current->kind == 14 || current->kind == 2)) {
            CollisionHit *collider = camera_volume_find_at_point(hero->f40, 0.25f);

            if (collider != 0 && (collider->flags & 1)) {
                return 0;
            }
            vars->holding[camera->player_index] = 1;
            vars->f30[camera->player_index] = 0;
            vars->held_frames[camera->player_index]++;
            if (vars->held_frames[camera->player_index] >= 6) {
                if ((player->f54 != 0 && player->f54->kind == 0x20) || current->kind == 0x20) {
                    vars->takeover_done[camera->player_index] = 1;
                    return 1;
                }
                if (current->kind == 0) {
                    camera->f7C = 5;
                }
                return 1;
            }
            if ((player->f54 != 0 && player->f54->kind == 0x20) || current->kind == 0x20) {
                vars->takeover_done[camera->player_index] = 1;
                return 1;
            }
            flat_direction(&ahead, hero->f58);
            camera_follow_steer_to_direction(camera->player_index, &ahead, 0.06981317f, 0.0f);
        } else {
            vars->held_frames[camera->player_index] = 0;
            vars->holding[camera->player_index] = 0;
        }
    } else {
        vars->held_frames[camera->player_index] = 0;
        if (vars->holding[camera->player_index] != 0) {
            vars->holding[camera->player_index] = 0;
            if (player->camera->kind == 0) {
                GameRecords *records = &player_action_records;
                CameraUseRecord *usage = &records->look_camera_usage;
                vu0_q along, to_camera, to_hero;
                f32 size;

                if (usage->use_count < 0xFFFF) {
                    usage->use_count++;
                }
                if (play_time_frames > usage->last_use_time) {
                    usage->last_use_time = play_time_frames;
                }
                usage->level_mask = usage->level_mask | (1 << ((current_level - 1) % 20)) | 0x80000000;
                along = vu0_scale_xyz(player->f90, vu0_float_x(dot(player->f90, player->camera->f0)));
                to_camera = vu0_sub_xyz(player->camera->f0, along);
                along = vu0_scale_xyz(player->f90, vu0_float_x(dot(player->f90, hero->fF0->fC0)));
                to_hero = vu0_sub_xyz(hero->fF0->fC0, along);
                size = length(to_hero);
                if (size != 0.0f) {
                    size *= length(to_camera);
                }
                if (size != 0.0f) {
                    f32 cosine = dot(to_hero, to_camera) / size;

                    if (1.5707964f - fast_asin(cosine) >= 1.3962634f) {
                        camera_reset(camera->player_index, 1);
                        return 0;
                    }
                }
                vars->f30[camera->player_index] = 25;
            }
        }
    }
    if (vars->f30[camera->player_index] != 0 && player->camera->kind != 0x20 && (player->f54 == 0 || player->f54->kind == 0x20)) {
        timer_tick_short(&vars->f30[camera->player_index]);
        flat_direction(&facing, hero->f58);
        camera_follow_steer_to_direction(camera->player_index, &facing, 0.13962634f, 0.0f);
    }
    return 0;
}
