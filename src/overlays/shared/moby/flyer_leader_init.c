#include "common.h"
#include "names/level_05.h"
#include "names/levels.h"
typedef struct { s32 a; s32 pad[7]; } Type1;
extern Type1 flyer_pack_links[];
extern void flyer_leader_gather_followers(void *);
extern void flyer_leader_teardown(void *, s32);
/* Sets up a pack leader: clears the link pool, sets a flag and spawns its followers by one of
   two routines. Returns 1. */
s32 flyer_leader_init(void *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    s32 i;
    *(u16 *)(vars + 0xEA) = 7;
    *(s32 *)(vars + 0x268) = 0;
    for (i = 99; i >= 0; i--) flyer_pack_links[i].a = 0;
    *(u16 *)(moby + 0x34) |= 4;
    if (*(u8 *)(vars + 0x1A8) && *(u8 *)(vars + 0x1A9)) flyer_leader_gather_followers(moby);
    else flyer_leader_teardown(moby, 1);
    return 1;
}
