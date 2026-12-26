#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x2F10];
    s32 player_index;
} Type1;

typedef struct {
    u8 pad0[0x3C];
    u8 f3C;
    u8 pad3D[2];
    u8 flags;
    s16 value;
    u8 pad42[6];
    Type1 *player;
    u8 pad4C[0x1C];
    s32 f68;
    s32 f6C;
} Type2;

typedef struct {
    u8 pad0[0xAC];
    Type2 *pvars;
} Type3;

typedef struct {
    u8 pad0[0x18];
    s32 pitch_inverts[3][4];
    s32 yaw_inverts[3][4];
} Type4;

extern s32 control_layout[];
extern Type4 game_settings;
extern s32 camera_invert_pitch[][10];
extern s32 camera_invert_yaw[][10];

/* Record the value and flags, then clear both slots for an inactive mode. */
void lesson_clear_camera_invert(Type3 *obj, s32 mode, s32 value, s32 flags)
{
    Type2 *state = obj->pvars;

    state->value = value;
    state->flags = flags;
    if (mode == 1 && state->f68 == 0) {
        camera_invert_yaw[control_layout[state->player->player_index]][state->f3C] = 0;
        game_settings.yaw_inverts[control_layout[state->player->player_index]][state->f3C] = 0;
        return;
    }
    if (mode == 2 && state->f6C == 0) {
        camera_invert_pitch[control_layout[state->player->player_index]][state->f3C] = 0;
        game_settings.pitch_inverts[control_layout[state->player->player_index]][state->f3C] = 0;
    }
}
