#include "common.h"
#include "names/levels.h"

typedef struct SpawnLink {
    s32 encounter;
    s32 f4;
    s32 wave;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    u8 f20;
    u8 state;
    u8 f22;
} SpawnLink;

extern void *func_L00_005C8EB8(void *);

/* Clears a moby's spawn link record and sets its state byte to 3. */
void spawn_link_clear(void *moby) {
    SpawnLink *link;

    link = func_L00_005C8EB8(moby);
    if (moby != 0 && link != 0) {
        link->encounter = 0;
        link->f4 = 0;
        link->wave = 0;
        link->f10 = 0;
        link->f14 = 0;
        link->f18 = 0;
        link->f1C = 0;
        link->f20 = 0;
        link->state = 3;
        link->f22 = 0;
    }
}
