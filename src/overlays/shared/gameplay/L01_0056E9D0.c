#include "common.h"
typedef struct {
    s32 f0;
    s32 f4;
    u8 pad8[0x10];
    s32 f18;
    s32 f1C;
    u8 f20;
    u8 f21;
    u8 f22;
} SpawnLink;
extern SpawnLink *func_L00_005C8EB8(void *);
/* Releases a moby's order: frees the order's moby slot and resets the order fields of the moby's
   spawn link. Returns 1. */
s32 func_L01_0056E9D0(void *order, void *moby) {
    SpawnLink *link;
    if (order && *(s32 *)(order + 0x14)) *(s32 *)(order + 0x14) = 0;
    if (!moby) return 1;
    link = func_L00_005C8EB8(moby);
    if (!link) return 1;
    link->f22 = 1;
    link->f18 = 0;
    link->f1C = 0;
    link->f20 = 0;
    link->f21 = 0;
    link->f4 = 0;
    return 1;
}
