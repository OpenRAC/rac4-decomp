#include "common.h"
#include "names/levels.h"

/* Sets bit 0x10000 of the flags word at +0xC of the object and returns 0. */
s32 ui_sprite_widget_set_skip_layout_level(void *object) {
    *(u32*)((u8*)object + 0xc) |= 0x10000; return 0;
}
