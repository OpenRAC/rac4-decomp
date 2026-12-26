#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x4];
    s32 x4;
    f32 x8;
    f32 xC;
    u8 pad10[0x24 - 0x10];
    s32 x24;
} Type1;

extern Type1 D_0032FC70;

extern s32 gui_context_current(void);
extern s32 gui_context_select(s32 a);
extern s32 gui_element_set_visible(s32 handle, s32 enabled);
extern s32 gui_element_set_text_level(s32 handle, u32 value);
extern s32 gui_element_set_font_level(s32 handle, u32 value);
extern s32 gui_element_set_color_level(s32 handle, u32 value);
extern s32 gui_element_set_color_by_id_level(s32 handle, u32 value);
extern s32 gui_element_set_scale_level(s32 handle, f32 a, f32 b);

/* When a text is given, sets up HUD element 0xE0001 with that text, color and scale and marks
   its timer block active; the previous level selection is restored afterwards. */
void hud_message_show(s32 value, s32 index, f32 scale) {
    s32 saved = gui_context_current();

    gui_context_select(4);
    if (value != 0) {
        gui_element_set_visible(0xE0001, 1);
        D_0032FC70.x8 = 2.0f;
        D_0032FC70.x4 = index;
        D_0032FC70.x24 |= 1;
        D_0032FC70.xC = scale;
        gui_element_set_text_level(0xE0001, value);
        gui_element_set_font_level(0xE0001, 1);
        gui_element_set_color_level(0xE0001, index);
        gui_element_set_color_by_id_level(0xE0001, 0x40000000);
        gui_element_set_scale_level(0xE0001, scale, scale);
    }
    gui_context_select(saved);
}
