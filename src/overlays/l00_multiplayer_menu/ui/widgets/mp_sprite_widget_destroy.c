#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 mp_sprite_widget_vtable[];
s32 mp_widget_destroy();

/* Restores the sprite vtable and runs the base widget destructor. */
s64 mp_sprite_widget_destroy(char * widget) {
    *(s32 *)(widget+88) = (s32)mp_sprite_widget_vtable;
    return mp_widget_destroy(widget);
}
