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
} AvOptionsTab;

extern void libc_strcpy(void *, void *);
extern s32 libc_sprintf(void *arg0, void *arg1, ...);
extern void *text_get_ntsc(s32);
extern s32 ui_palette_get_color_ntsc(s32, s32);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern void gui_layout_instantiate_ntsc(s32 *group, s32 type, s32 owner);
extern void gui_element_set_visible(s32, s32);
extern s32 gui_element_set_text_ntsc(s32, void *);
extern s32 gui_element_set_corner_colors_ntsc(s32 handle, s32 a, s32 b, s32 c, s32 d);
extern s32 gui_set_page_root_ntsc(s32 index, s32 handle);
extern s32 av_options_page;
extern AvOptionsTab av_options_tabs_pal[];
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

    gui_layout_instantiate_ntsc(&av_options_page, 0x25, -1);
    gui_set_page_root_ntsc(0xF, av_options_page);
    gui_element_set_text_ntsc(ui_id_offset(&av_options_page, av_options_tabs_pal[0].f8), text_get_ntsc(0x2347));
    gui_element_set_text_ntsc(ui_id_offset(&av_options_page, av_options_tabs_pal[1].f8), text_get_ntsc(0x2348));
    gui_element_set_text_ntsc(ui_id_offset(&av_options_page, av_options_tabs_pal[2].f8), text_get_ntsc(0x2349));
    gui_element_set_text_ntsc(ui_id_offset(&av_options_page, av_options_tabs_pal[3].f8), text_get_ntsc(0x234A));
    gui_element_set_text_ntsc(ui_id_offset(&av_options_page, av_options_tabs_pal[4].f8), text_get_ntsc(0x3503));
    gui_element_set_text_ntsc(ui_id_offset(&av_options_page, av_options_tabs_pal[5].f8), text_get_ntsc(0x234B));
    gui_element_set_text_ntsc(ui_id_offset(&av_options_page, av_options_tabs_pal[6].f8), text_get_ntsc(0x234D));
    gui_element_set_visible(ui_id_offset(&av_options_page, 0xA), 0);
    gui_element_set_visible(ui_id_offset(&av_options_page, 0x23), 0);
    gui_element_set_visible(ui_id_offset(&av_options_page, 0x15), 0);
    a = ui_palette_get_color_ntsc(1, 0);
    b = ui_palette_get_color_ntsc(1, 2);
    gui_element_set_corner_colors_ntsc(ui_id_offset(&av_options_page, 0x20), b, a, b, a);
    gui_element_set_corner_colors_ntsc(ui_id_offset(&av_options_page, 0x1D), b, a, b, a);
    gui_element_set_corner_colors_ntsc(ui_id_offset(&av_options_page, 0x1A), b, a, b, a);
    text_buffer = av_options_prompt_text;
    format = av_options_prompt_format;
    s = text_get_ntsc(0x234F);
    libc_sprintf(text_buffer, format, s, text_get_ntsc(0x2350));
    gui_element_set_text_ntsc(ui_id_offset(&av_options_page, 0x13), text_buffer);
    gui_element_set_text_ntsc(ui_id_offset(&av_options_page, 0x14), text_get_ntsc(0x2F25));
    libc_strcpy(av_options_choice_texts, text_get_ntsc(0x176));
    libc_strcpy(av_options_choice_texts + 0x30, text_get_ntsc(0x175));
    libc_strcpy(av_options_sound_mode_names, text_get_ntsc(0x236));
    libc_strcpy(av_options_sound_mode_names + 0x30, text_get_ntsc(0x237));
}
