/* cflags: -G0 */
/* C adapted from rac4-decomp func_004D92F0 (commit 5d517a2) */
#include "common.h"
#include "names/game.h"


/* Starts the current player's state change when its state at +0x390 is at least 2, then marks the entry. */
extern void func_00497980(s32);
extern s32 gui_context_current(void);
extern void func_004A1310(void *);
extern void func_004A1358(void *);
extern s32 D_00320178[];


/* Moves the selection of the 34-entry picture list when it has at least two rows (nonzero
   argument picks func_004A1358, zero func_004A1310), plays the move sound and marks dirty bit 2. */
void func_004D8AF0(s32 direction) {
    s32 *page;
    void *list;
    s32 player;

    player = gui_context_current();
    page = (s32 *)((player * 0x3AC) + (s32)&D_00320178[0]);
    list = (u8 *)page + 0x340;

    if (*(s32 *)((u8 *)list + 0x50) >= 2) {
        if (direction != 0) {
            func_004A1358(list);
        } else {
            func_004A1310(list);
        }
        func_00497980(0);
        *((s32 *)page + 2) = *((s32 *)page + 2) | 2;
    }
}
