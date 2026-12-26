#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern void *func_L00_005C8EB8(void *);
extern s32 level_splines_short[];
extern s32 moby_array;

typedef struct {
    void *f0;
    void *order;
    s32 f8;
    s32 fC;
    s32 spline;
    s32 target_moby;
    s32 f18;
    s32 f1C;
    s8 has_order;
    s8 state;
    s8 f22;
} SpawnLink;

/* Gives a moby an order: records it in the moby's spawn link with the spline and target moby it
   names, and stores the moby and the float in the order. Does nothing when the order already has
   a moby. */
s32 spawn_link_set_order(void *owner, u8 *order, void *moby, f32 weight) {
    SpawnLink *link;

    if (!moby) {
        return 1;
    }
    if (*(s32 *)(order + 0x14) != 0) {
        return 1;
    }
    link = func_L00_005C8EB8(moby);
    if (!link) {
        return 1;
    }
    link->f0 = owner;
    link->order = order;
    link->spline = (*(s32 *)order != -1) ? level_splines_short[*(s32 *)order] : 0;
    link->target_moby = (*(s32 *)(order + 4) != -1) ? (moby_array + (*(s32 *)(order + 4) << 8)) : 0;
    link->f1C = *(s32 *)(order + 8);
    link->has_order = 1;
    link->state = 0;
    link->f22 = 0;
    *(void **)(order + 0x14) = moby;
    *(f32 *)(order + 0x18) = weight;
    return 1;
}
