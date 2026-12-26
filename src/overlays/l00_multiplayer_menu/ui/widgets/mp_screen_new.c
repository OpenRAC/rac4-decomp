#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void *mp_widget_construct_base(void *arg0);
extern s32 mp_screen_vtable[];

/* Constructs the base menu screen: sets its vtable, clears the 96 widget pointers ending at
   +0x22C and sets the selection, help and other ids to none. */
void *mp_screen_new(void *screen) {
    s32 *widget_slot;
    s32 i;

    mp_widget_construct_base(screen);
    *(s32 *)((u8 *)screen + 0x58) = (s32)mp_screen_vtable;
    i = 0x5F;
    widget_slot = (s32 *)((u8 *)screen + 0x22C);
    *((u8 *)screen + 0x234) = 0;
    *(u32 *)((u8 *)screen + 0x23C) = 0xFFFFFFFF;
    *(s32 *)((u8 *)screen + 0xAC) = 0;
    *(u32 *)((u8 *)screen + 0x240) = 0xFFFFFFFF;
    do {
        *widget_slot = 0;
        i -= 1;
        widget_slot -= 1;
    } while (i >= 0);
    *(s32 *)((u8 *)screen + 0x9C) = *(s32 *)((u8 *)screen + 0x254) = *(s32 *)((u8 *)screen + 0x250) =
        *(s32 *)((u8 *)screen + 0x230) = -1;
    *(s32 *)((u8 *)screen + 0xA0) = -1;
    *(s32 *)((u8 *)screen + 0x24C) = (s32)((u8 *)screen + 0x260);
    return screen;
}
