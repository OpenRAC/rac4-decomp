#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 ui_list_update(void *);
extern void func_004CED70(void);
extern void func_004CEDB0(void);
extern void func_004CEE70(void);
extern void func_004CEFB0(void);
extern void func_005014B0(s32 a0);
extern s32 gui_context_current(void);
extern u8 challenge_menu_screens[];

/* Per-frame update of the current player's level challenge list screen: handles input in state
   0, leaves state 1, runs func_005014B0 in state 2, then redraws what the dirty bits 1, 2 and 4
   ask for and updates the list. */
void func_004CEB68(s32 arg0) {
    u8 *entry = challenge_menu_screens + gui_context_current() * 0x103C;
    switch (*(s32 *)entry) {
    case 1:
        *(s32 *)entry = 0;
        break;
    case 2:
        func_005014B0(arg0);
        break;
    case 0:
        func_004CEFB0();
        break;
    }
    if (*(s32 *)(entry + 8) & 1) {
        func_004CED70();
    }
    if (*(s32 *)(entry + 8) & 2) {
        func_004CEDB0();
    }
    ui_list_update(entry + 0xF90);
    if (*(s32 *)(entry + 8) & 4) {
        func_004CEE70();
    }
}
