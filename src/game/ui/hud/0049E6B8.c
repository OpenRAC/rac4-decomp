#include "common.h"
#include "names/game.h"

extern s32 gui_element_set_visible(u32 id, s32 enabled);
extern s32 gui_element_set_text();
extern s32 gui_element_set_color(s32 handle, u32 value);
extern u8 D_307074[];
extern u8 D_307220[];

static inline u32 address(u32 base, u32 offset)
{
    return base + offset;
}

/* Adds a button with the given text to a message box; a null text adds nothing. */
void func_0049E6B8(s32 context, s32 text) {
    u8 *box;

    if (context == 4) {
        box = D_307074;
    } else {
        box = D_307220 + (context << 9);
    }
    if (text != 0) {
        gui_element_set_text(((u32)context << 6) + address(*(u32 *)(box + 0x10) << 1, 0x130006));
        gui_element_set_visible(((u32)context << 6) + address(*(u32 *)(box + 0x10) << 1, 0x130006), 1);
        gui_element_set_visible(((u32)context << 6) + address(*(u32 *)(box + 0x10) << 1, 0x130005), 1);
        gui_element_set_color(((u32)context << 6) + address(*(u32 *)(box + 0x10) << 1, 0x130006), 0x80808080);
        *(s32 *)(box + 0x10) = *(s32 *)(box + 0x10) + 1;
    }
}
