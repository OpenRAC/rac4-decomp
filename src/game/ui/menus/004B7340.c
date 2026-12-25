/* cflags: -G0 */
/* C adapted from rac4-decomp func_004B7238 (commit 5d517a2) */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"


typedef struct {
    u8 f0;
    u8 pad1[3];
    s32 f4;
    s32 f8;
} Type2;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    u8 pad14[0x194 - 0x14];
    Type2 f194[8];
    s32 f1F4;
} Type1;

extern Type1 pause_menu_states[];
extern s32 gui_context_current(void);
extern s32 func_004A0208(s32);
/* The callee reads two arguments (index, value); these callers also pass a third that the callee overwrites, so it is declared without a parameter list. */
extern void func_0049B1A0();

/* Refreshes the +0x10 word of the current player's 0x1F8-byte record, then notifies the owner. */

/* Stores the value from func_004A0208 in the +0x10 word of the current player's 0x1F8-byte menu
   record, then pushes menu screen 0x13. */
void func_004B7340(void) {
    s32 player = gui_context_current();
    pause_menu_states[player].f10 = func_004A0208(player);
    func_0049B1A0(player, 0x13, player * 0x1F8);
}
