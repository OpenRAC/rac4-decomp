/* cflags: @divpad */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad00[0x10];
    u32 flags;
    f32 speed;
    u8 pad18[4];
    f32 side;
    u8 pad20[4];
    f32 pitch;
} StickState;

typedef struct {
    u8 pad00[0x100];
    f32 x;
    f32 y;
} StickInput;

typedef struct {
    u8 pad00[0x134];
    StickInput *input;
    u8 pad138[0x470 - 0x138];
} CameraHero;

typedef struct {
    u8 pad00[0x70];
    u8 *state;
    u8 pad74[0x20];
    s32 slot;
} LookCamera;

typedef struct {
    u8 pad00[0x402];
    s16 locked;
    u8 pad404[0x2F10 - 0x404];
    s32 profile;
} LookHero;

typedef struct {
    u8 pad00[0xA8];
    u8 pad[10];
} Settings;

typedef struct {
    u16 count;
    u8 pad02[2];
    u32 time;
    u32 mask;
} LookStat;

typedef struct {
    u8 pad00[0x90];
    LookStat look;
} StatBlock;

extern Settings game_settings;
extern s32 camera_invert_pitch[][10];
extern s32 camera_invert_yaw[][10];
extern CameraHero player_records[];
extern StatBlock player_action_records;
extern f32 str_pw_v_pw_v_pw_v[];
typedef struct {
    s32 value;
} Mode;

extern Mode is_multiplayer;
s32 camera_look_held_frames = 0;
s32 camera_look_input_counted = 0;
extern u32 play_time_frames;
extern s32 current_level;
extern LookHero *local_hero_get_pal(s32);

static inline void count_look_input(void) {
    LookStat *stat;
    s32 bit;
    u32 now;

    if (player_action_records.look.count < 0xFFFF) {
        player_action_records.look.count++;
    }
    stat = &player_action_records.look;
    now = play_time_frames;
    if (stat->time < now) {
        stat->time = now;
    }
    bit = (current_level - 1) % 20;
    camera_look_input_counted = 1;
    stat->mask = stat->mask | (1 << bit) | 0x80000000;
}

/* Read this player's look stick into x and y, applying the invert options, the lock and the stored turn speed. */
void camera_read_look_stick(LookCamera *camera, f32 *x, f32 *y) {
    StickState *state = (StickState *)(camera->state + 0x1E0);
    CameraHero *hero_entry = &player_records[camera->slot];
    LookHero *hero = local_hero_get_pal(camera->slot);
    s32 profile_index = hero->profile;
    f32 f, turn;

    if ((state->flags & 1) || hero->locked != 0) {
        *x = 0;
    } else {
        *x = hero_entry->input->x;
        if (camera_invert_yaw[game_settings.pad[profile_index]][profile_index] == 0) {
            *x = -*x;
        }
    }
    if (*x == 0) {
        if (is_multiplayer.value == 0) {
            camera_look_held_frames = 0;
            camera_look_input_counted = 0;
        }
        turn = state->side;
        if (turn != 0) {
            *x = turn;
        }
    } else {
        turn = str_pw_v_pw_v_pw_v[camera->slot];
        state->speed = turn;
        if (is_multiplayer.value == 0) {
            camera_look_held_frames++;
            if (camera_look_input_counted == 0 && camera_look_held_frames >= 0xD) {
                count_look_input();
            }
        }
    }
    if ((state->flags & 2) || hero->locked != 0) {
        *y = 0;
        if (*y == 0) {
            *y = state->pitch / 0.6981317f;
        }
    } else {
        f = hero_entry->input->y;
        *y = -f;
        if (camera_invert_pitch[game_settings.pad[profile_index]][profile_index] == 0) {
            *y = f;
        }
        if (*y == 0) {
            *y = state->pitch / 0.6981317f;
        }
    }
}
