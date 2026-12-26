/* cflags: -ffast-math */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x1C];
    s32 active;
    u8 pad20[0x10];
} Row48;

typedef struct {
    u8 pad0[0x44];
    s32 active;
    u8 pad48[8];
} Row80;

typedef struct {
    u8 pad0[0x10];
    s16 level;
} Stats;

typedef struct {
    u8 pad0[0x2E20];
    f32 value;
    u8 pad2E24[0x2EF0 - 0x2E24];
    u8 *object;
    u8 pad2EF4[0x2F10 - 0x2EF4];
    s32 index;
} Player;

typedef struct {
    u8 pad0[8];
    u8 *first;
    u8 *second;
    s32 handle;
    u8 pad14[4];
    s32 partial;
    Player *owner;
} State;

extern Stats player_progress;
extern u8 *hero_health_gain_mobys[2];
extern Row48 D_L00_003DF390[];
extern Row80 D_L00_003DF5D0[];

extern s32 hero_health_gain_is_full_refill(void);
extern u8 *moby_spawn_pal(s32 classId, s32 privateSize);
extern s32 point_light_add(const void *position, f32 x, f32 y, f32 z, f32 w, f32 size);

/* Update the player value and create a single effect with two child objects per slot. */
void hero_apply_max_health_gain(Player *player)
{
    s32 partial = 0;
    u8 *object;
    State *state;
    s32 i;

    if (!hero_health_gain_is_full_refill()) {
        s32 level = player_progress.level;
        f32 limit;

        partial = 1;
        level += (s32)(level * 0.4f);
        player->value += (s32)(level / 3.0f);
        limit = player_progress.level + 1;
        player->value = limit < player->value ? limit : player->value;
    } else {
        player->value = player_progress.level + 1;
    }

    if (hero_health_gain_mobys[player->index] != NULL) {
        return;
    }
    object = moby_spawn_pal(0xCE7, 0x80);
    if (!object) {
        return;
    }
    state = *(State **)(object + 0xAC);
    object[0x30] = 0xFF;
    *(u16 *)(object + 0x32) = 0xFF;
    state->partial = partial;
    state->owner = player;
    object[0x20] = 0;
    for (i = 11; i >= 0; i--) {
        D_L00_003DF390[i].active = 0;
    }
    for (i = 63; i >= 0; i--) {
        D_L00_003DF5D0[i].active = 0;
    }
    state->handle = point_light_add(state->owner->object + 0x10, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    state->first = moby_spawn_pal(0xCEB, 0x80);
    state->second = moby_spawn_pal(0xCEC, 0x80);
    if (state->first) {
        **(s32 **)(state->first + 0xAC) = 0;
        state->first[0x30] = 0xFF;
        *(u16 *)(state->first + 0x32) = 0xFF;
    }
    if (state->second) {
        **(s32 **)(state->second + 0xAC) = 0;
        state->second[0x30] = 0xFF;
        *(u16 *)(state->second + 0x32) = 0xFF;
    }
    hero_health_gain_mobys[player->index] = object;
}
