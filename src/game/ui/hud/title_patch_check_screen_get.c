#include "common.h"
#include "names/game.h"

extern s32 gui_screen_init(s32 *, s32, s32, s32, s32, s32);
extern char D_00307908[];
extern char D_004A2440[];
extern char D_004A2680[];
extern char title_memcard_dialog_update[];

s32 D_002215C4 = 0;

/* Initialize the referenced object once and return it. */
void *title_patch_check_screen_get(void) {
    if (D_002215C4 == 0) {
        gui_screen_init((s32 *)D_00307908, (s32)D_004A2440, (s32)D_004A2680, (s32)title_memcard_dialog_update, 0, 0);
        D_002215C4 = 1;
    }
    return D_00307908;
}
