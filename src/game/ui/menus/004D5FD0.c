#include "common.h"
#include "names/game.h"

extern u8 D_31D100[];
extern s32 ui_list_update(void *a0);
extern void func_004D6098(void);
extern void func_004D62F0(void);
extern void func_004D64F0(void);
extern void func_005014B0(s32 a0);
extern s32 gui_context_current(void);

/* Per-frame update of the current player's results screen: runs its state, updates the list and
   refreshes what the dirty bits ask for. */
void func_004D5FD0(s32 screen) {
    s32 *page = (s32 *)(gui_context_current() * 0x528 + D_31D100);

    switch (page[0]) {
    case 0:
        page[0] = 2;
        break;
    case 1:
        func_005014B0(screen);
        break;
    case 2:
        func_004D6098();
        break;
    }
    if (page[1] & 1) {
        func_004D64F0();
    }
    ui_list_update((u8 *)page + 0x4BC);
    if (page[1] & 2) {
        func_004D62F0();
    }
}
