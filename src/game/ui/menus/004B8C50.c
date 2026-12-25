/* cflags: -mvu0-use-vf0-vf11 */
#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
} Type1;

extern s32 libc_sprintf(void *arg0, void *arg1, ...);
extern s32 text_get(s32);
extern s32 func_00497848(s32);
extern s32 func_00498918(s32, s32);
extern s32 func_004A09E8(s32);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern void func_00501638(s32 *group, s32 type, s32 owner);
extern void func_00501730(s32 *group, s32 a, f32 value);
extern s32 gui_element_set_position(s32 handle, f32 a, f32 b);
extern s32 func_00504E68(s32, s32, s32);
extern s32 gui_element_set_visible(s32, s32);
extern s32 gui_element_set_shadow(s32, s32);
extern s32 gui_element_set_text(s32, s32);
extern s32 gui_element_set_color(s32, u32);
extern s32 gui_element_set_corner_colors(s32 handle, s32 a, s32 b, s32 c, s32 d);
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 gui_context_current(void);
extern s32 func_00505B70(s32 index, s32 handle);
extern s32 gui_group_append_element(u32, s32);

extern s32 options_menu_page;
extern Type1 D_003D9370[];
extern u8 D_00171D38[];
extern f32 D_003D1D98[][2];
extern char D_0021F888[];
extern char D_0030A130[];

/* Creates the options page: tab titles, gradient and text elements, and the 13 labels placed and
   scaled by the language or video setting at +0xBD of D_00171D38. */
void func_004B8C50(void)
{
    s32 a;
    s32 b;
    s32 i;
    s32 element;
    s32 s;
    s32 player;
    char *text_buffer;
    char *format;
    f32 scale;

    player = gui_context_current();
    func_00501638(&options_menu_page, 0x21, -1);
    func_00505B70(0xF, options_menu_page);
    func_00501730(&options_menu_page, -1, func_00497848(player));
    gui_element_set_text(ui_id_offset(&options_menu_page, D_003D9370[0].f8), text_get(0x15E3));
    gui_element_set_text(ui_id_offset(&options_menu_page, D_003D9370[1].f8), text_get(0x2373));
    gui_element_set_text(ui_id_offset(&options_menu_page, D_003D9370[2].f8), text_get(0x2374));
    gui_element_set_text(ui_id_offset(&options_menu_page, D_003D9370[3].f8), text_get(0x2F1E));
    gui_element_set_text(ui_id_offset(&options_menu_page, D_003D9370[4].f8), text_get(0x18F));
    gui_element_set_text(ui_id_offset(&options_menu_page, D_003D9370[5].f8), text_get(0x507));
    a = func_00498918(1, 0);
    b = func_00498918(1, 2);
    gui_element_set_corner_colors(ui_id_offset(&options_menu_page, 0x17), b, a, b, a);
    text_buffer = D_0030A130;
    format = D_0021F888;
    s = text_get(0x234F);
    libc_sprintf(text_buffer, format, s, text_get(0x2350));
    gui_element_set_text(ui_id_offset(&options_menu_page, 0x13), (s32)text_buffer);
    gui_element_set_text(ui_id_offset(&options_menu_page, 0x14), text_get(0x112));
    for (i = 0; i < 13; i++) {
        element = ui_id_offset(&options_menu_page, i + 0xB4);
        func_004A09E8(element);
        gui_element_set_position(element, D_003D1D98[i][0], D_003D1D98[i][1]);
        switch (D_00171D38[0xBD]) {
        case 2:
            scale = 0.8f;
            break;
        case 3:
            scale = 0.8f;
            break;
        case 4:
            scale = 1.0f;
            break;
        case 5:
            scale = 1.0f;
            break;
        default:
            scale = 1.0f;
            break;
        }
        gui_element_set_size(element, scale, scale);
        gui_element_set_shadow(element, 1);
        if (i < 5) {
            func_00504E68(element, 2, 3);
        } else {
            func_00504E68(element, 1, 3);
        }
        gui_element_set_visible(element, 1);
        gui_element_set_color(element, 0x80D0D0D0);
        gui_group_append_element(options_menu_page, element);
    }
}
