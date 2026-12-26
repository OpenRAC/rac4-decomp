/* cflags: -fno-schedule-insns */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_context_current(void);
extern u8 av_options_tabs[];
extern u8 av_options_states_short[];

/* Calls the function at +0x10 of the `av_options_tabs` entry for slot `gui_context_current`(), with mode 1 or -1 for arg0. */
void av_options_change_value(s32 arg0) {
    s32 *entry;
    u8 *temp;
    u32 mode;

    entry = (s32 *)(av_options_states_short + (gui_context_current() * 0x14));
    temp = av_options_tabs;
    mode = 1;
    if (arg0 != 0) {
        mode = 0xFFFFFFFF;
    }
    temp -= -(entry[1] * 0x14);
    ((void (*)(u32, u8 *, s32, s32))(*(u32 *)(temp + 0x10)))(mode, temp, 1, 0x14);
}
