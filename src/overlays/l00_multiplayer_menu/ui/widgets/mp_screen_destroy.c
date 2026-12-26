#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void func_007107C0();
extern s32 mp_screen_vtable[];

/* Destroys the base menu screen: restores its vtable, clears the widget pointers and runs the
   parent destructor with `flags`. */
void mp_screen_destroy(void *screen, s32 flags) {
    s32 i;
    s32 *widget_slot;
    *(s32 *)((u8 *)screen + 0xAC) = 0;
    *(s32 **)((u8 *)screen + 0x58) = mp_screen_vtable;
    widget_slot = (s32 *)((u8 *)screen + 0x22C);
    for (i = 0x5F; i >= 0; i--) {
        *widget_slot = 0;
        widget_slot = (s32 *)((u8 *)widget_slot - 4);
    }
    *(s32 *)((u8 *)screen + 0x230) = -1;
    func_007107C0(screen, flags);
}
