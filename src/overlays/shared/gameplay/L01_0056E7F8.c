#include "common.h"

typedef struct SpawnLink {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    u8 f20;
    u8 f21;
    u8 f22;
} SpawnLink;

extern void *func_L00_005C8EB8(void *);

/* Clears a moby's spawn link record and sets its state byte to 3. */
void func_L01_0056E7F8(void *moby) {
    SpawnLink *link;

    link = func_L00_005C8EB8(moby);
    if (moby != 0 && link != 0) {
        link->f0 = 0;
        link->f4 = 0;
        link->f8 = 0;
        link->f10 = 0;
        link->f14 = 0;
        link->f18 = 0;
        link->f1C = 0;
        link->f20 = 0;
        link->f21 = 3;
        link->f22 = 0;
    }
}
