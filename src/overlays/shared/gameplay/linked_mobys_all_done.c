#include "common.h"
#include "names/level_15.h"
#include "names/levels.h"

extern u8 *moby_array;
extern void *func_L00_005DEBD0(s32, s32, s32);

/* Returns 1 when every one of the four mobys listed at pvars+0x70 passes its check callback
   (class table 0x14); missing entries and callbacks count as passing. */
s32 linked_mobys_all_done(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    s32 i;

    for (i = 0; i < 4; i++) {
        s32 id = *(s32 *)(vars + 0x70 + i * 4);
        u8 *entry;
        void *cb;
        if (id == -1) continue;
        entry = moby_array + (id << 8);
        cb = func_L00_005DEBD0(*(s16 *)(entry + 0xBC), 0x14, 8);
        if (cb == 0 || ((void **)cb)[1] == 0) continue;
        if (((s32 (*)(void *))((void **)cb)[1])(entry) == 0) return 0;
    }
    return 1;
}
