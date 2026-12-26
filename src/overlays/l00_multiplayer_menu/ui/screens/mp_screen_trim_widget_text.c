#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern void libc_memset(void *, s32, s32);
extern void libc_strcpy(void *, void *);
extern s32 libc_strlen(u8 *);
extern f32 gui_element_get_width_level(s32 handle);

/* Copies a widget's text into the screen's buffer and drops characters from the front until it
   fits the width of element `width_element`; a lead byte 0x80 takes two bytes. */
void mp_screen_trim_widget_text(u8 *screen, s32 slot, s32 width_element) {
    s32 slot_offset;
    u8 *widgets;
    u8 *text;
    f32 max_width;
    f32 bounds[4];
    slot_offset = slot * 4;
    widgets = screen + 0xB0;
    libc_strcpy(screen + 0x5C, (void *)(*(s32 (**)(void *))(*(s32 *)(*(s32 *)(widgets + slot_offset) + 0x58) + 0xF4))(*(void **)(widgets + slot_offset)));
    text = screen + 0x5C;
    libc_memset(bounds, 0, 0x10);
    max_width = gui_element_get_width_level(width_element);
    if (screen[0x5C] != 0) {
        if ((*(s32 (**)(void *, void *))(*(s32 *)(*(s32 *)(widgets + slot_offset) + 0x58) + 0x6C))(*(void **)(widgets + slot_offset), bounds) != 0) {
            while (max_width < bounds[2] && libc_strlen(text) != 0) {
                if ((*text ^ 0x80) == 0) {
                    text = text + 1;
                }
                text = text + 1;
                (*(void (**)(void *, u8 *))(*(s32 *)(*(s32 *)(widgets + slot_offset) + 0x58) + 0xE8))(*(void **)(widgets + slot_offset), text);
                (*(s32 (**)(void *, void *))(*(s32 *)(*(s32 *)(widgets + slot_offset) + 0x58) + 0x6C))(*(void **)(widgets + slot_offset), bounds);
            }
        }
    }
}
