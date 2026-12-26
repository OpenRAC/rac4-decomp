#include "common.h"
#include "names/levels.h"

typedef struct SpawnLink {
    s32 encounter;
    s32 order;
    s32 wave;
    s32 spawn_slot;
    s32 spline;
    s32 target_moby;
    s32 f18;
    s32 f1C;
    u8 f20;
    u8 state;
    u8 f22;
} SpawnLink;

extern void *func_L00_005C8EB8(void *);

/* Fills a moby's spawn link record with its encounter, wave and spawn slot, state 2, and marks
   it active. */
void spawn_link_assign(void *moby, s32 encounter, s32 wave, s32 slot) {
    SpawnLink *link;

    link = func_L00_005C8EB8(moby);
    if (moby != 0 && link != 0) {
        link->encounter = encounter;
        link->order = 0;
        link->wave = wave;
        link->spawn_slot = slot;
        link->spline = 0;
        link->target_moby = 0;
        link->f18 = 0;
        link->f1C = 0;
        link->f20 = 0;
        link->state = 2;
        link->f22 = 1;
    }
}
