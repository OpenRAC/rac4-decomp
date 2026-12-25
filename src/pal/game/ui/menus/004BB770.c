/* PAL version of func_004BA958: one text less, and three entries are hidden. */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
} Type1;

extern void libc_strcpy(void *, void *);
extern s32 libc_sprintf(void *arg0, void *arg1, ...);
extern void *text_get(s32);
extern s32 func_00498918(s32, s32);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern void func_00501638(s32 *group, s32 type, s32 owner);
extern void func_00506000(s32, s32);
extern s32 gui_element_set_text(s32, void *);
extern s32 gui_element_set_corner_colors(s32 handle, s32 a, s32 b, s32 c, s32 d);
extern s32 func_00505B70(s32 index, s32 handle);
extern s32 av_options_page;
extern Type1 D_003D95A0[];
extern char D_0021F980[];
extern char D_0030A460[];
extern char D_0030A4E0[];
extern char D_0030A540[];

/* Creates the second options page: eight tab titles, three slider gradients, title texts and
   copies of the two pairs of choice strings. */
void func_004BB770(void)
{
    s32 a;
    s32 b;
    void *s;
    char *text_buffer;
    char *format;

    func_00501638(&av_options_page, 0x25, -1);
    func_00505B70(0xF, av_options_page);
    gui_element_set_text(ui_id_offset(&av_options_page, D_003D95A0[0].f8), text_get(0x2347));
    gui_element_set_text(ui_id_offset(&av_options_page, D_003D95A0[1].f8), text_get(0x2348));
    gui_element_set_text(ui_id_offset(&av_options_page, D_003D95A0[2].f8), text_get(0x2349));
    gui_element_set_text(ui_id_offset(&av_options_page, D_003D95A0[3].f8), text_get(0x234A));
    gui_element_set_text(ui_id_offset(&av_options_page, D_003D95A0[4].f8), text_get(0x3503));
    gui_element_set_text(ui_id_offset(&av_options_page, D_003D95A0[5].f8), text_get(0x234B));
    gui_element_set_text(ui_id_offset(&av_options_page, D_003D95A0[6].f8), text_get(0x234D));
    func_00506000(ui_id_offset(&av_options_page, 0xA), 0);
    func_00506000(ui_id_offset(&av_options_page, 0x23), 0);
    func_00506000(ui_id_offset(&av_options_page, 0x15), 0);
    a = func_00498918(1, 0);
    b = func_00498918(1, 2);
    gui_element_set_corner_colors(ui_id_offset(&av_options_page, 0x20), b, a, b, a);
    gui_element_set_corner_colors(ui_id_offset(&av_options_page, 0x1D), b, a, b, a);
    gui_element_set_corner_colors(ui_id_offset(&av_options_page, 0x1A), b, a, b, a);
    text_buffer = D_0030A460;
    format = D_0021F980;
    s = text_get(0x234F);
    libc_sprintf(text_buffer, format, s, text_get(0x2350));
    gui_element_set_text(ui_id_offset(&av_options_page, 0x13), text_buffer);
    gui_element_set_text(ui_id_offset(&av_options_page, 0x14), text_get(0x2F25));
    libc_strcpy(D_0030A4E0, text_get(0x176));
    libc_strcpy(D_0030A4E0 + 0x30, text_get(0x175));
    libc_strcpy(D_0030A540, text_get(0x236));
    libc_strcpy(D_0030A540 + 0x30, text_get(0x237));
}
