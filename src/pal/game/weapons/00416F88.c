#include "common.h"
#include "names/pal/game.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct Type1 {
    u8 pad00[0x10];
    u128 f10;
    u8 f20;
    u8 pad21[0x8B];
    u8 *fAC;
    u8 padB0[0xC];
    s16 fBC;
} Type1;

extern s32 func_00453D80(void *);
extern void ribbon_draw(void *, void *, s32, void *, f32);
extern s32 D_00221388;
extern u8 D_003CD4C0[];

/* Draw the link between two valid objects or clear the stale target. */
void func_00416F88__pal(Type1 *object)
{
    u8 *data = object->fAC;
    Type1 *target;

    if (func_00453D80(data + 0x1F0) == 0) {
        target = *(Type1 **)(data + 0x1F4);
        if (target != NULL && target->fBC == object->fBC
            && target->f20 != 0xFE && target->f20 != 0xFD) {
            *(u128 *)(data + 0x180) = object->f10;
            *(u128 *)(data + 0x1C0) = target->f10;
            ribbon_draw(&D_00221388, data + 0x170, 2, D_003CD4C0, 1.0f);
            return;
        }
    }
    *(Type1 **)(data + 0x1F4) = NULL;
}
