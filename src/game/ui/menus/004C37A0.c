#include "common.h"
#include "names/game.h"

/* Registers the current owner's entry in D_30B7F8 with func_004976C8 using the callbacks, then calls func_00497980 with 0x15 on success or 4 on failure. */
extern s32 func_004976C8(s32 *value_ptr, s32 param_a, s32 mode, void (*before)(void), void (*after)(void), s32 param_b);
extern void func_00497980(s32 arg0);
extern s32 gui_context_current(void);
extern u8 D_30B7F8[];
extern void func_004C33D0(void);
extern void func_004C34D8(void);
extern void func_004C3310(void);

/* Moves the alpha mod cursor over the selectable entries in direction arg0, playing sound 0x15
   on a move and sound 4 otherwise. */
void func_004C37A0(s32 direction) {
    s32 context;
    u32 menu_address;

    context = gui_context_current();
    menu_address = context * 0x74 + (u32)D_30B7F8;
    if (func_004976C8((s32 *)(menu_address + 0x18), 8, direction, func_004C33D0, func_004C34D8, (s32)func_004C3310) != 0) {
        func_00497980(0x15);
        return;
    }
    func_00497980(4);
}
