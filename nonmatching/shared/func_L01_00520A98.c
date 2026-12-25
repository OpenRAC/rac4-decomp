/* Not matching yet: SIZE ours 412 / disc 436 (tools/try_func.py func_L01_00520A98 --diff). Not part of the build. */
#include "common.h"

typedef int Quad __attribute__((mode(TI)));

typedef struct {
    Quad position;
    Quad angles;
    u8 pad20[0x190 - 0x20];
    Quad heroPosition;
    u8 pad1A0[0x470 - 0x1A0];
} Camera;

extern Camera D_00230280[];
extern u8 *D_00222990;
extern s32 D_0021E824;

extern u8 *func_0043A518(s32, s32);
extern void func_0043A9D0(u8 *, s32);
extern void func_L01_00538E60(u8 *, Quad *, Quad *);
extern u8 *func_00510BE8(s32);

/* Switches the player's camera to a scripted pose at the given position and facing. */
void func_L01_00520A98(s32 player, Quad position, Quad *facing, s32 mode, s32 value, s32 owner)
{
    Quad rot;
    Quad oldpos;
    Quad oldrot;
    u8 *object = func_0043A518(player, 5);
    u8 *base = *(u8 **)(D_00222990 + *(s16 *)(object + 0x84) * 0x20 + 0x1C);
    u8 *data;
    u8 *sub;

    rot = *facing;
    oldpos = D_00230280[player].position;
    oldrot = D_00230280[player].angles;
    func_0043A9D0(object, mode == 4);
    object[0x7D] = 1;
    data = *(u8 **)(object + 0x70);
    sub = data + 0xE0;
    *(Quad *)(object + 0x30) = position;
    D_00230280[player].position = position;
    *(Quad *)(object + 0x40) = rot;
    *(Quad *)(data + 0x80) = position;
    *(Quad *)(data + 0x90) = rot;
    *(s32 *)(sub + 0x40) = owner;
    object[0x88] = mode;
    base[0x20] = 0;
    if (mode == 2) {
        goto set_value;
    }
    if (mode == 3) {
        *(f32 *)(sub + 0x44) = 1.0f;
        *(s32 *)(sub + 0x48) = 0;
        *(Quad *)(object + 0x30) = oldpos;
        *(Quad *)(object + 0x40) = oldrot;
        *(Quad *)(data + 0x110) = D_00230280[player].heroPosition;
        func_L01_00538E60(data + 0xFC, &oldpos, &D_00230280[player].heroPosition);
set_value:
        *(s32 *)(sub + 4) = value;
        *(s32 *)(data + 0xE0) = value;
    }
    if (D_0021E824 != 1) {
        *(s32 *)(func_00510BE8(*(s32 *)(object + 0x94)) + 0x3F4) = 2;
    }
}
