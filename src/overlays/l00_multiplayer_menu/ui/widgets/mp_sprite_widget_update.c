/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

typedef struct MpSpriteWidget MpSpriteWidget;
struct MpSpriteWidget {
    char _p0[0x4];
    s32 state;
    char _p8[0x54];
    s32 element;
    s32 image_index;
    char _p64[0x10];
    s32 color;
};

s32 func_0069CC48(s32, s32, s32);
s32 func_0069D408(s32, s32);
s32 func_0069D5D8(s32, s32);

/* Applies flags, color and image index to the sprite element, or hides it in state 1. */
void mp_sprite_widget_update(MpSpriteWidget *widget) {
    s32 temp_a0;
    s32 temp_v1;

    temp_v1 = widget->state;
    if ((temp_v1 != 0) && (temp_a0 = widget->element, (temp_a0 != 0))) {
        if (temp_v1 == 1) {
            func_0069CC48(temp_a0, 1, 0);
            return;
        }
        func_0069CC48(temp_a0, 1, 1);
        func_0069D408(widget->element, widget->color);
        func_0069D5D8(widget->element, widget->image_index);
    }
}
