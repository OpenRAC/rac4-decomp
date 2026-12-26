#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
extern void mp_widget_destroy(void *, s32);
extern u8 mp_screen_vtable[];
/* Destroys the base menu screen: restores its vtable, clears the widget pointers and runs the
   parent destructor with `flags`. */
void mp_screen_destroy(void *screen, s32 flags) {
    s32 count;
    s32 *entry;
    *(s32 *)((s8 *)screen + 0xAC) = 0;
    *(s32 *)((s8 *)screen + 0x58) = (s32)mp_screen_vtable;
    count = 0x5F;
    entry = (s32 *)((s8 *)screen + 0x22C);
    do {
        *entry = 0;
        count -= 1;
        entry -= 1;
    } while (count >= 0);
    *(s32 *)((s8 *)screen + 0x230) = -1;
    mp_widget_destroy(screen, flags);
}
