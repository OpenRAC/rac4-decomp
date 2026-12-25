#include "common.h"
#include "names/level_00.h"

typedef struct {
    u8 pad0[0x22];
    s16 f22;
    s16 f24;
} State;

typedef struct {
    u8 pad0[0x1C];
    s32 f1C;
    u8 pad20[0x2C];
} Entry;

typedef struct {
    Entry entries[64];
    s32 count;
} Table;

extern s32 func_L00_005AB2E8(s32 arg0, s32 *arg1, s32 *arg2);

extern State text_screen_state[];
extern Table text_screen_pages[];

// Advances the cursor in `text_screen_state` across `text_screen_pages` entries using func_L00_005AB2E8.
s32 func_L00_005AB468(void) {
    s32 a;
    s32 b;

    if (text_screen_state[0].f22 == -1) {
        text_screen_state[0].f22 = 0;
        text_screen_state[0].f24 = 0;
        return 1;
    }
    if (func_L00_005AB2E8(text_screen_pages[0].entries[text_screen_state[0].f22].f1C, &a, &b) != 0 &&
        text_screen_pages[0].entries[text_screen_state[0].f22].f1C != 0) {
        text_screen_state[0].f22 = a;
        text_screen_state[0].f24 = b;
        return 1;
    }
    text_screen_state[0].f22++;
    text_screen_state[0].f24 = 0;
    return text_screen_state[0].f22 < text_screen_pages[0].count;
}
