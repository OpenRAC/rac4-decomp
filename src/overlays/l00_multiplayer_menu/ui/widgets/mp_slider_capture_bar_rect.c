/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

s32 func_0069C438(s32, void *, void *);
s32 gui_element_get_position_level(s32, void *, void *);

/* Reads the bar element's position and size into the widget. */
void mp_slider_capture_bar_rect(void *slider) {
    s32 temp_a0;

    temp_a0 = *(s32 *)((u32)slider + 0x5C);
    if (temp_a0 != 0) {
        gui_element_get_position_level(temp_a0, (void *)((u32)slider + 0x60), (void *)((u32)slider + 0x64));
        func_0069C438(*(s32 *)((u32)slider + 0x5C), (void *)((u32)slider + 0x68), (void *)((u32)slider + 0x6C));
    }
}
