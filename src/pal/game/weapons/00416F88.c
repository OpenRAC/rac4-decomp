#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct MineMoby {
    u8 pad00[0x10];
    u128 position;
    u8 state;
    u8 pad21[0x8B];
    u8 *pvars;
    u8 padB0[0xC];
    s16 class_id;
} MineMoby;

extern s32 timer_tick_byte(void *);
extern void ribbon_draw(void *, void *, s32, void *, f32);
extern s32 D_00221388;
extern u8 mine_link_ribbon_style[];

/* Draw the link between two valid objects or clear the stale target. */
void func_00416F88__pal(MineMoby *object)
{
    u8 *data = object->pvars;
    MineMoby *target;

    if (timer_tick_byte(data + 0x1F0) == 0) {
        target = *(MineMoby **)(data + 0x1F4);
        if (target != NULL && target->class_id == object->class_id
            && target->state != 0xFE && target->state != 0xFD) {
            *(u128 *)(data + 0x180) = object->position;
            *(u128 *)(data + 0x1C0) = target->position;
            ribbon_draw(&D_00221388, data + 0x170, 2, mine_link_ribbon_style, 1.0f);
            return;
        }
    }
    *(MineMoby **)(data + 0x1F4) = NULL;
}
