/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_11.h"
#include "names/levels.h"

extern s32 moby_scroll_glow_queue();
extern s32 moby_pool_release(void *object);
s32 D_00220E50 = 0;
s32 scroll_glow_pool_color = 0;
s32 D_00220E58 = 0;
char D_00220E60[8] = {0};
char D_00220E68[8] = {0};
char D_00220E70[8] = {0};

/* On the first call (state 0) fills the private data with default strings and values and runs
   `moby_pool_release`; every call then runs `moby_scroll_glow_queue`. */
void scroll_glow_pool_moby_update(void *moby) {
    u8 *bytes = (u8 *)moby;
    u8 *vars = *(u8 **)(bytes + 0xAC);
    s32 v;
    if (bytes[0x20] == 0) {
        bytes[0x20] = 1;
        *(char **)(vars + 0x14) = D_00220E60;
        *(char **)(vars + 0x10) = D_00220E68;
        *(s32 *)(vars + 0xC) = 0;
        *(s32 *)(vars + 4) = D_00220E50;
        *(s32 *)(vars + 0x18) = scroll_glow_pool_color;
        v = D_00220E58;
        *(char **)(vars + 8) = D_00220E70;
        *(s32 *)(vars + 0x1C) = v;
        *(s32 *)vars = 0;
        *(s32 *)(vars + 0x20) = scroll_glow_pool_color;
        moby_pool_release(moby);
    }
    moby_scroll_glow_queue(moby);
}
