#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void func_0015DB88(void *arg0, s32 arg1);
extern u8 ui_widget_vtable[];

/* Sprite widget destructor: restores the base widget vtable and frees the widget when bit 0 of
   flags is set. */
void ui_sprite_widget_destroy(void *widget, s32 flags) {
    *(void **)((u32)widget + 0x8) = ui_widget_vtable;
    if ((flags & 1) != 0) {
        func_0015DB88(widget, flags & 1);
    }
}
