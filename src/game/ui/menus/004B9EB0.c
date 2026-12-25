#include "common.h"
#include "names/core.h"
#include "names/game.h"

extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern s32 text_get(s32);
extern void func_00497980(s32 arg0);
extern void func_0049E790(s32, const char *, void (*)(s32), s32, s32, s32, s32, f32);
extern void func_0049EF30(s32 index);
extern void func_004BA888(void);
extern void func_004BAD50(s32 a0);
extern void func_005014B0(s32 *a0);
extern s32 gui_context_current(void);
extern void func_004BACD8(s32);

extern s8 D_0030A260[];
extern s32 D_0030A490[];

s32 D_0021F8D0 = 0;
extern s32 D_0021F8D4;
u8 D_0021F8D8 = 0;
u8 D_0021F8D9 = 0;
extern u8 D_0021F8DA;

/* Per-frame update of the display and sound page, including the display-mode change: after 15
   frames it switches and asks for confirmation, and reverts when 900 frames pass without an
   answer. */
void func_004B9EB0(s32 *screen) {
    s32 player = gui_context_current();
    s32 *state = (s32 *)((u8 *)D_0030A490 + player * 0x14);
    s32 frames;

    switch (*state) {
    case 1:
        *state = 0;
        break;
    case 2:
        func_005014B0(screen);
        break;
    case 0:
        func_004BA888();
        break;
    }
    if (D_0021F8D9 != 0) {
        D_0021F8D0++;
        if (D_0021F8D0 >= 15) {
            func_004BAD50(1);
            D_0021F8D8 = 1;
            D_0021F8D0 = 0;
            D_0021F8D4 = 0;
            libc_sprintf(D_0030A260, (s8 *)text_get(0x3263), 15);
            func_0049E790(gui_context_current(), D_0030A260, func_004BACD8, 3, 0, 1, 0, -1.0f);
            D_0021F8D9 = 0;
        }
    }
    if (D_0021F8D8 != 0) {
        frames = ++D_0021F8D4;
        if (frames >= 900) {
            func_00497980(4);
            func_0049EF30(player);
            D_0021F8D8 = 0;
            func_004BAD50(0);
            D_0021F8DA = 0;
            return;
        }
        frames = (900 - frames) / 60 + 1;
        libc_sprintf(D_0030A260, (s8 *)text_get(0x3263), frames);
    }
}
