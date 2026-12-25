/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 func_004983E8(s32 a0);
void func_0049B208(s32 a0);
void func_004D8818(void);
void func_004D8AF0(s32 a0);
s32 gui_context_current(void);

/* Reads the menu button and runs the back, list movement or exit action of the 34-entry picture
   screen. */
void func_004D8770(void) {
    s32 player;
    s32 temp_v0;
    s32 direction;

    direction = 0;
    player = gui_context_current();
    temp_v0 = func_004983E8(6);
    switch (temp_v0) {
    case 2:
        func_0049B208(player);
        return;
    case 7:
        direction = 1;
        /* fallthrough */
    case 8:
        func_004D8AF0(direction);
        break;
    case 13:
        func_004D8818();
        break;
    }
}
