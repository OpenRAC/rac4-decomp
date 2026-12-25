#include "common.h"
#include "names/game.h"
#include "names/level_01.h"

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
extern CameraType *D_00222990;
extern s32 D_0021E824;

extern u8 *func_0043A518(s32, s32);
extern void func_0043A9D0(u8 *, s32);
extern void func_L01_00538E60(u8 *, Quad *, Quad *);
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
void func_L01_00520A98(s32 player, Quad position, Quad *facing, s32 mode, s32 value, s32 owner)
{
    Quad rot;
    Quad oldpos;
    Quad oldrot;
    u8 *object = func_0043A518(player, 5);
    u8 *state = D_00222990[*(s16 *)(object + 0x84)].state;
    u8 *data;
    u8 *sub;

    rot = *facing;
    copy_quad(&oldpos, &cameras[player].position);
    copy_quad(&oldrot, &cameras[player].angles);
    func_0043A9D0(object, mode == 4);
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
        func_L01_00538E60(data + 0xFC, &oldpos, hero_position(&cameras[player]));
        /* fall through */
    case 2:
        *(s32 *)(sub + 4) = value;
        *(s32 *)(data + 0xE0) = value;
    }
    if (D_0021E824 != 1) {
        *(s32 *)(local_hero_get(*(s32 *)(object + 0x94)) + 0x3F4) = 2;
    }
}
