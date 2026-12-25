/* cflags: -G0 */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
/* C adapted from RAC4 func_004B7080; field/category differences measured from retail. */

extern s32 gui_context_current(void);
extern s32 func_004A0208(s32);
/* The callee reads two arguments (index, value); these callers also pass a third that the callee overwrites, so it is declared without a parameter list. */
extern void func_0049B1A0();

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
/* Store the player owner handle in its retail field and register the category. */
void func_004B72E8(void) {
    s32 idx = gui_context_current();
    s32 val = func_004A0208(idx);
    s32 off = idx * 0x1F8;
    pause_menu_states[idx].fC = val;
    func_0049B1A0(idx, 0x11, off);
}
