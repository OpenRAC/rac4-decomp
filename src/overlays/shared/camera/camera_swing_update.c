#include "common.h"
#include "vu0.h"
#include "names/level_01.h"
#include "names/levels.h"
typedef struct {
    s32 f0;
    s32 f4;
    f32 f8;
    f32 fC;
} PalPlayerEffect;

typedef struct {
    u8 pad00[0x400];
    PalPlayerEffect effect;
    u8 pad410[0x60];
} PalPlayerEffectSlot;

typedef void (*PalPlayerEffectCallback)(s32 index);

extern u8 cameras[];

void func_L01_0051F7E0(s32 index, s32 flag, f32 a, f32 b);
void func_L01_00524958(s32 index);
void func_L01_00537B20(s32 index, PalPlayerEffectCallback callback);

typedef struct {
    vu0_q basis[3];
    vu0_q position;
} Transform;

extern void camera_swing_init(u8 *);
extern void camera_swing_place_and_aim(s32);
extern void camera_move_with_collision(s32, vu0_q *, f32);

/* Refresh a changed player transform, then update the position and clear the pending flag. */
void camera_swing_update(u8 *obj)
{
    u8 *player = cameras + *(s32 *)(obj + 0x94) * 0x470;
    u8 *info = player + 0x150;
    u8 *link = *(u8 **)(obj + 0x70) + 0xB8;
    s32 mode;
    s32 special = 0x2B;
    Transform *src = (Transform *)obj;

    do {
        mode = *(s32 *)(info + 0x100);
    } while (0);
    if ((mode == special || ((u32)mode - 0x23U) < 3) &&
        *(s32 *)(link + 8) != *(s32 *)(info + 0x138)) {
        Transform *dst;

        (*(Transform **)(player + 0x54))->position = src->position;
        dst = *(Transform **)(player + 0x54);
        dst->basis[0] = src->basis[0];
        dst->basis[1] = src->basis[1];
        dst->basis[2] = src->basis[2];
        camera_swing_init(obj);
        *(s32 *)(cameras + *(s32 *)(obj + 0x94) * 0x470 + 0x334) = 0x2D;
    }
    camera_swing_place_and_aim((s32)obj);
    camera_move_with_collision(*(s32 *)(obj + 0x94), &src->position, 0.5f);
    *(s32 *)(*(u8 **)(obj + 0x70) + 0x80) = 0;
}
