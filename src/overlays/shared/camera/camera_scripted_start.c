#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef int Quad __attribute__((mode(TI)));

typedef struct {
    Quad position;
    Quad angles;
    u8 pad20[0x190 - 0x20];
    Quad heroPosition;
    u8 pad1A0[0x470 - 0x1A0];
} Camera;

typedef struct {
    u8 pad00[0x1C];
    u8 *state;
} CameraType;

extern Camera cameras[];
extern CameraType *level_camera_records;
extern s32 multiplayer_match_mode;

extern u8 *camera_find_by_class(s32, s32);
extern void camera_switch_to(u8 *, s32);
extern void vector_to_angles_between(u8 *, Quad *, Quad *);
extern u8 *local_hero_get(s32);

/* Copies one quadword. */
static __inline__ void copy_quad(Quad *to, const Quad *from) {
    *to = *from;
}

/* The place of the hero as the camera knows it. */
static __inline__ Quad *hero_position(Camera *camera) {
    return &camera->heroPosition;
}

/* Switches the player's camera to the scripted one (class 5) at the given position and facing. In mode 3 it starts from
   the old pose instead and aims at the hero. */
void camera_scripted_start(s32 player, Quad position, Quad *facing, s32 mode, s32 value, s32 owner)
{
    Quad rot;
    Quad oldpos;
    Quad oldrot;
    u8 *object = camera_find_by_class(player, 5);
    u8 *state = level_camera_records[*(s16 *)(object + 0x84)].state;
    u8 *data;
    u8 *sub;

    rot = *facing;
    copy_quad(&oldpos, &cameras[player].position);
    copy_quad(&oldrot, &cameras[player].angles);
    camera_switch_to(object, mode == 4);
    object[0x7D] = 1;
    data = *(u8 **)(object + 0x70);
    sub = data + 0xE0;
    *(Quad *)(object + 0x30) = position;
    copy_quad(&cameras[player].position, &position);
    *(Quad *)(object + 0x40) = rot;
    *(Quad *)(data + 0x80) = position;
    *(Quad *)(data + 0x90) = rot;
    *(s32 *)(sub + 0x40) = owner;
    object[0x88] = mode;
    state[0x20] = 0;
    switch (mode) {
    case 3:
        *(f32 *)(sub + 0x44) = 1.0f;
        *(s32 *)(sub + 0x48) = 0;
        *(Quad *)(object + 0x30) = oldpos;
        *(Quad *)(object + 0x40) = oldrot;
        copy_quad((Quad *)(data + 0x110), &cameras[player].heroPosition);
        vector_to_angles_between(data + 0xFC, &oldpos, hero_position(&cameras[player]));
        /* fall through */
    case 2:
        *(s32 *)(sub + 4) = value;
        *(s32 *)(data + 0xE0) = value;
    }
    if (multiplayer_match_mode != 1) {
        *(s32 *)(local_hero_get(*(s32 *)(object + 0x94)) + 0x3F4) = 2;
    }
}
