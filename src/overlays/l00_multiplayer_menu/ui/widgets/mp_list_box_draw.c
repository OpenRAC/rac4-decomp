#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    s32 f0;
    s32 f4;
    u8 pad8[0x14 - 0x8];
    s32 f14;
    u8 pad18[0x5C - 0x18];
    s32 h[512];
    s32 count;
    char text[0x101][0x100];
    char title[0x100];
    s32 sel;
    u8 padA64[4];
    f32 x;
    f32 y;
    u8 padA70[0xE70 - 0xA70];
    s32 rows;
    s32 scroll;
    u8 flag;
    u8 padE79[0xE90 - 0xE79];
    s32 icon;
} MpListBox;

extern void mp_list_box_fix_scroll(MpListBox *);
extern void gui_element_set_flags_level(s32, s32, s32);
extern void gui_element_set_size_level(s32, f32, f32);
extern void gui_element_set_text_level(s32, char *);
extern void gui_element_set_color_level(s32, s32);
extern void gui_element_set_font_level(s32, s32);
extern char mp_list_box_blank_text[];

/* Draw the title or the visible rows of the menu. */
void mp_list_box_draw(MpListBox *p) {
    u32 col;
    s32 i;
    s32 j;
    s32 *h;
    s32 normal;
    s32 disabled;
    s32 on;
    u32 selected;

    if (p->f4 != 0) {
        mp_list_box_fix_scroll(p);
        if (p->f4 == 3) {
            col = 0x80808080;
        } else if (p->f4 == 4) {
            col = 0x80D6CBBE;
        } else if (p->f4 == 5) {
            col = 0x66A6BEFA;
        } else {
            col = 0x80D6CBBE;
            if (p->f4 == 6) {
                col = 0x66A6BEFA;
            }
        }
        if (p->f14 != 0) {
            gui_element_set_flags_level(p->f14, 1, 0);
        }
        if (p->count == 0) {
            gui_element_set_size_level(p->h[0], p->x, p->y);
            gui_element_set_flags_level(p->h[0], 1, 1);
            gui_element_set_text_level(p->h[0], p->title);
            gui_element_set_color_level(p->h[0], col);
            if (p->icon != -1) {
                gui_element_set_font_level(p->h[0], p->icon);
            }
            for (j = 1; j < p->rows; j++) {
                gui_element_set_flags_level(p->h[j], 1, 0);
            }
        } else {
            i = 0;
            if (p->rows > 0) {
                selected = 0x66A6BEFA;
                h = p->h;
                do {
                    normal = 2;
                    disabled = 3;
                    on = 1;
                    if (p->scroll + i < p->count) {
                        if (p->f4 == normal) {
                            col = 0x80D6CBBE;
                        } else if (p->f4 == disabled) {
                            col = 0x80808080;
                        } else if (p->flag == on) {
                            col = 0x80D6CBBE;
                            if (p->f4 >= 5) {
                                if (p->scroll + i == p->sel) {
                                    col = selected;
                                }
                            }
                        } else {
                            col = 0x80D6CBBE;
                        }
                        gui_element_set_size_level(*h, p->x, p->y);
                        gui_element_set_flags_level(*h, 1, 1);
                        gui_element_set_text_level(*h, p->text[p->scroll + i]);
                        gui_element_set_color_level(*h, col);
                    } else {
                        gui_element_set_size_level(*h, p->x, p->y);
                        gui_element_set_flags_level(*h, 1, 0);
                        gui_element_set_text_level(*h, mp_list_box_blank_text);
                        gui_element_set_color_level(*h, col);
                    }
                    i++;
                    h++;
                } while (i < p->rows);
            }
        }
    }
}
