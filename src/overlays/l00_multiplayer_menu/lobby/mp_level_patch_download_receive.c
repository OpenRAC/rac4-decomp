#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

/* Set flags on `mp_menu_manager` and call `libc_memcpy` when field conditions are met. */
extern void libc_memcpy(u8 *, u8 *, s32);
extern void *mp_menu_manager;
extern void *level_patch_download_data;
extern s32 level_patch_download_size;

/* Handles a transfer event. State 0 marks it in progress and copies the data (at most 0x10000
   bytes); no event or state 2 marks it finished. */
void mp_level_patch_download_receive(void *arg0, void *event) {
    u8 *menu;
    s32 state_or_size;
    s32 *q;

    if (event == 0)
        goto set2;
    state_or_size = *(s32 *)((u8 *)event + 0x10);
    if (state_or_size == 0) {
        menu = (u8 *)mp_menu_manager;
        menu[0x5C] = 1;
        menu[0x5D] = 0;
        q = (s32 *)((u8 *)event + 0xC);
        state_or_size = *q;
        if (state_or_size <= 0x10000) {
            level_patch_download_size = state_or_size;
            libc_memcpy(level_patch_download_data, *(u8 **)((u8 *)event + 8), *q);
        } else {
            level_patch_download_size = 0;
        }
        return;
    }
    if (state_or_size == 2)
        goto set2;
    return;
set2:
    {
        u8 *menu_done = (u8 *)mp_menu_manager;
        menu_done[0x5D] = 1;
        menu_done[0x5C] = 0;
    }
}
