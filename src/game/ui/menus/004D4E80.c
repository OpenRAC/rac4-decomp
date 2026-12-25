#include "common.h"
#include "names/game.h"

typedef struct {
    s32 type;
    s32 id;
    s32 price;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 available;
} Type1;

typedef struct {
    s32 f0;
    s32 f4;
    Type1 *f8;
} Type2;

typedef struct {
    char _p0[0x54];
    s32 f54;
} Type3;

extern const char *text_get(s32);
extern void text_format_signed_number(char *buf, s32 value, s32 show_plus);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 gui_element_set_visible(s32 handle, s32 enabled);
extern s32 gui_element_set_text(u32 id, const char *text);
extern s32 gui_element_set_color(s32 handle, u32 value);
extern s32 gui_element_set_image_index(s32 handle, u32 value);
/* Keep the retail gp-relative loads. The strong definitions are in src/pal/game/ui/menus/004D6590.c. */
s32 D_0021FBB4 __attribute__((weak)) = 0;
s32 D_0021FBB0 __attribute__((weak)) = 0;
extern char D_0031B9C4[];

/* Row callback of the shop list: type 0 shows a heading; other rows show name, price (or a free
   text), gray out when unavailable and color the selected and equipped ones. */
void func_004D4E80(Type3 *list, Type2 *row, s32 arg2) {
    Type1 *s;
    char *price_text;

    s = row->f8;
    gui_element_set_visible(ui_id_offset(&row->f4, 6), s->type == 0);
    gui_element_set_visible(ui_id_offset(&row->f4, 2), s->type != 0);
    if (s->type == 0) {
        gui_element_set_text(ui_id_offset(&row->f4, 7), text_get(s->f14));
        return;
    }
    gui_element_set_image_index(ui_id_offset(&row->f4, 4), 0x7534);
    gui_element_set_text(ui_id_offset(&row->f4, 3), text_get(s->f14));
    if (s->price == 0) {
        gui_element_set_text(ui_id_offset(&row->f4, 5), text_get(0x30DC));
    } else {
        price_text = D_0031B9C4 + arg2 * 16;
        text_format_signed_number(price_text, s->price, 0);
        gui_element_set_text(ui_id_offset(&row->f4, 5), price_text);
    }
    if (s->available != 0) {
        gui_element_set_color(ui_id_offset(&row->f4, 4), 0x80808080);
        gui_element_set_color(ui_id_offset(&row->f4, 3), 0x80808080);
        if (s->price == 0) {
            gui_element_set_color(ui_id_offset(&row->f4, 5), 0x8040D0D0);
        } else {
            gui_element_set_color(ui_id_offset(&row->f4, 5), 0x80D0D0D0);
        }
    } else {
        gui_element_set_color(ui_id_offset(&row->f4, 4), 0x80404040);
        gui_element_set_color(ui_id_offset(&row->f4, 3), 0x80404040);
        gui_element_set_color(ui_id_offset(&row->f4, 5), 0x80404080);
    }
    if (list->f54 == arg2) {
        gui_element_set_color(ui_id_offset(&row->f4, 4), 0x80D0D0D0);
        gui_element_set_color(ui_id_offset(&row->f4, 3), 0x80D0D0D0);
    }
    switch (s->type) {
    case 11:
        if (s->id == D_0021FBB4) {
            gui_element_set_color(ui_id_offset(&row->f4, 4), 0x8040D0D0);
            gui_element_set_color(ui_id_offset(&row->f4, 3), 0x8040D0D0);
        }
        break;
    case 10:
        if (s->id == D_0021FBB0) {
            gui_element_set_color(ui_id_offset(&row->f4, 4), 0x8040D0D0);
            gui_element_set_color(ui_id_offset(&row->f4, 3), 0x8040D0D0);
        }
        break;
    }
}
