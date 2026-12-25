#include "common.h"
#include "vu0.h"
#include "pal/player_effect.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    vu0_q basis[3];
    vu0_q position;
} Transform;

extern void func_L01_00523C88(u8 *);
extern void camera_swing_place_and_aim(s32);
extern void func_L01_0053B7F8(s32, vu0_q *, f32);

/* Refresh a changed player transform, then update the position and clear the pending flag. */
void func_L01_00524C28(u8 *obj)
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
        func_L01_00523C88(obj);
        *(s32 *)(cameras + *(s32 *)(obj + 0x94) * 0x470 + 0x334) = 0x25;
    }
    camera_swing_place_and_aim((s32)obj);
    func_L01_0053B7F8(*(s32 *)(obj + 0x94), &src->position, 0.5f);
    *(s32 *)(*(u8 **)(obj + 0x70) + 0x80) = 0;
}
