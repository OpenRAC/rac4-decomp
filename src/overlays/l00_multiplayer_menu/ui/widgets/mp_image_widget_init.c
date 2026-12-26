#include "common.h"
#include "names/levels.h"

extern void mp_widget_init(void *arg0, void *arg1);

/* Initializes the base widget, copies the frame element and settings, marks both sprites and the
   image as unset and sets the color to neutral gray. */
void mp_image_widget_init(s8 *widget, s8 *desc) {
    mp_widget_init(widget, desc);
    *(s32 *)(widget + 0x5C) = *(s32 *)(desc + 0x40);
    *(s32 *)(widget + 0x60) = *(s32 *)(desc + 0x44);
    *(u8 *)(widget + 0x6C) = *(u8 *)(desc + 0x48);
    *(s32 *)(widget + 0x64) = -1;
    *(s32 *)(widget + 0x68) = -1;
    *(s32 *)(widget + 0x70) = -1;
    *(s32 *)(widget + 0x74) = 0;
    *(u8 *)(widget + 0x78) = 0;
    *(s32 *)(widget + 0x7C) = 0x80808080;
}
