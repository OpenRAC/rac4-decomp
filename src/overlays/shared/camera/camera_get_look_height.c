#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0xBC];
    s16 kind;
} Moby;

typedef struct {
    u8 pad0[0x2B0];
    Moby *moby;
} Vehicle;

typedef struct {
    u8 pad0[0x266D];
    u8 squeezed;
    u8 pad266E[0x2EF4 - 0x266E];
    Vehicle *vehicle;
} Hero;

typedef struct {
    u8 pad0[0x12C];
    s32 index;
    Hero *hero;
} Camera;

typedef struct {
    u8 pad0[0x434];
    f32 height;
    u8 pad438[0x470 - 0x438];
} Player;

extern Player mp_players[];

/* The height a camera looks at: the player's own one while he is squeezed, more in the vehicle of kind 0x2054. */
f32 camera_get_look_height(Camera *camera) {
    Hero *hero = camera->hero;
    f32 height;

    if (hero == NULL) {
        return 1.1100293f;
    }
    if (hero->squeezed) {
        Player *player = &mp_players[camera->index];

        return player->height;
    }
    if (hero->vehicle != NULL) {
        height = 1.5184364f;
        if (hero->vehicle->moby->kind != 0x2054) {
            return 1.1100293f;
        }
    } else {
        height = 1.1100293f;
    }
    return height;
}
