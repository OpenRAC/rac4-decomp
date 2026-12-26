#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_13.h"
#include "names/pal/levels.h"

extern s32 coll_sphere_push(u8 *, s32, u8 *, f32);
extern void *hero_list[];
/* The range helper stores its selected actor at +0x18 of the result. */
typedef struct {
    u8 pad00[0x18];
    u8 *actor;
} RangeResult;

extern RangeResult D_0023F100;

// Returns 1 if a `hero_list` slot already tracks arg0 at count >= 2, else if the scaled
// range check passes and the selected actor has flag 0x20 and one of seven ids.
s32 floor_button_is_pressed_l13(u8 *arg0) {
    void *obj;
    s32 i;
    u8 *actor;
    s16 id;
    f32 scaled;

    /* The loop reads the next slot even on the last iteration. */
    obj = hero_list[0];
    i = 0;
    do {
        if (obj != NULL && *(void **)((u8 *)obj + 0x2EC) == (void *)arg0 &&
            *(s32 *)((u8 *)obj + 0x2F0) >= 2) {
            return 1;
        }
        i += 1;
        obj = hero_list[i];
    } while (i < 10);
    scaled = *(f32 *)(arg0 + 0x70) * 1.1f;
    if (coll_sphere_push(arg0 + 0x10, 5, arg0, scaled / *(f32 *)(*(u8 **)(arg0 + 0x24) + 0x24)) == 0) {
        return 0;
    }
    actor = D_0023F100.actor;
    if (actor == NULL) {
        return 0;
    }
    if ((*(u16 *)(actor + 0x34) & 0x20) == 0) {
        return 0;
    }
    id = *(s16 *)(actor + 0xBC);
    if (id == 0x1A4E || id == 0x1AA0 || id == 0x1BD3 ||
        id == 0x16BE || id == 0x1BA0 || id == 0xC5D || id == 0x268B) {
        return 1;
    }
    return 0;
}
