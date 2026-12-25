#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 ui_list_update(void *);
extern void func_004CF910(void);
extern void func_004CF950(void);
extern void func_004CFA40(void);
extern void func_004CFCC0(void);
extern void func_005014B0(s32 a0);
extern s32 gui_context_current(void);
extern u8 help_log_screens[];

/* Per-frame update of the current player's help log screen: handles input in state 0, leaves
   state 1, runs func_005014B0 in state 2, then redraws what the dirty bits 1, 2 and 4 ask for
   and updates the list. */
void func_004CF778(s32 arg0) {
    u8 *entry = help_log_screens + gui_context_current() * 0x9E0;
    switch (*(s32 *)entry) {
    case 1:
        *(s32 *)entry = 0;
        break;
    case 2:
        func_005014B0(arg0);
        break;
    case 0:
        func_004CFCC0();
        break;
    }
    if (*(s32 *)(entry + 8) & 1) {
        func_004CF910();
    }
    if (*(s32 *)(entry + 8) & 2) {
        func_004CF950();
    }
    ui_list_update(entry + 0x974);
    if (*(s32 *)(entry + 8) & 4) {
        func_004CFA40();
    }
}
