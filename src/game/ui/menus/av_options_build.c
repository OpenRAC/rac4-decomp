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
} AvOptionsTab;

extern void libc_strcpy(void *, void *);
extern s32 libc_sprintf(void *arg0, void *arg1, ...);
extern void *text_get(s32);
extern s32 ui_palette_get_color(s32, s32);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern void gui_layout_instantiate(s32 *group, s32 type, s32 owner);
extern s32 gui_element_set_text(s32, void *);
extern s32 gui_element_set_corner_colors(s32 handle, s32 a, s32 b, s32 c, s32 d);
extern s32 gui_set_page_root(s32 index, s32 handle);

extern s32 av_options_page;
extern AvOptionsTab av_options_tabs[];
extern char av_options_prompt_format[];
extern char av_options_prompt_text[];
extern char av_options_choice_texts[];
extern char av_options_sound_mode_names[];

/* Creates the second options page: eight tab titles, three slider gradients, title texts and
   copies of the two pairs of choice strings. */
void av_options_build(void)
{
    s32 a;
    s32 b;
    void *s;
    char *text_buffer;
    char *format;

    gui_layout_instantiate(&av_options_page, 0x25, -1);
    gui_set_page_root(0xF, av_options_page);
    gui_element_set_text(ui_id_offset(&av_options_page, av_options_tabs[0].f8), text_get(0x2347));
    gui_element_set_text(ui_id_offset(&av_options_page, av_options_tabs[1].f8), text_get(0x2348));
    gui_element_set_text(ui_id_offset(&av_options_page, av_options_tabs[2].f8), text_get(0x2349));
    gui_element_set_text(ui_id_offset(&av_options_page, av_options_tabs[3].f8), text_get(0x234A));
    gui_element_set_text(ui_id_offset(&av_options_page, av_options_tabs[4].f8), text_get(0x3503));
    gui_element_set_text(ui_id_offset(&av_options_page, av_options_tabs[5].f8), text_get(0x234B));
    gui_element_set_text(ui_id_offset(&av_options_page, av_options_tabs[6].f8), text_get(0x234C));
    gui_element_set_text(ui_id_offset(&av_options_page, av_options_tabs[7].f8), text_get(0x234D));
    a = ui_palette_get_color(1, 0);
    b = ui_palette_get_color(1, 2);
    gui_element_set_corner_colors(ui_id_offset(&av_options_page, 0x20), b, a, b, a);
    gui_element_set_corner_colors(ui_id_offset(&av_options_page, 0x1D), b, a, b, a);
    gui_element_set_corner_colors(ui_id_offset(&av_options_page, 0x1A), b, a, b, a);
    text_buffer = av_options_prompt_text;
    format = av_options_prompt_format;
    s = text_get(0x234F);
    libc_sprintf(text_buffer, format, s, text_get(0x2350));
    gui_element_set_text(ui_id_offset(&av_options_page, 0x13), text_buffer);
    gui_element_set_text(ui_id_offset(&av_options_page, 0x14), text_get(0x2F25));
    libc_strcpy(av_options_choice_texts, text_get(0x176));
    libc_strcpy(av_options_choice_texts + 0x30, text_get(0x175));
    libc_strcpy(av_options_sound_mode_names, text_get(0x236));
    libc_strcpy(av_options_sound_mode_names + 0x30, text_get(0x237));
}
