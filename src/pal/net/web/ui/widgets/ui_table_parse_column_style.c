/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "network_diagnostic.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad00[0xF4];
    s32 fontSize;
    f32 height;
    u8 padFC[4];
    const char *className;
    u32 id;
    s32 text;
    s32 highlightText;
    s32 fill;
    u8 pad114[4];
    s32 line;
    s32 highlight;
} RowStyle;

extern char str_grid_tag_cpp[];
extern u8 str_height_5[], str_font_size_9[], str_line_color_8[], str_highlight_line_color_6[];
extern u8 str_text_color_9[], str_highlight_text_color_6[], str_fill_color_7[], str_highlight_fill_color_6[];
extern u8 str_class_11[];
extern u32 web_ui_next_element_id[];
extern s32 ui_read_float_attribute(void *, const u8 *, f32 *);
extern s32 ui_read_int_attribute(s32, s32, s32 *);
extern s32 ui_read_color_attribute(s32, s32, s32 *);
extern s32 xml_node_attribute(void *, const u8 *);

/* Read row attributes and assign a new id. Both highlights share the same field. */
s32 ui_table_parse_column_style(RowStyle *style, s32 node)
{
    s32 *highlight;
    u32 id;

    if (!node) {
        assert_fail(str_grid_tag_cpp, 0x530);
        return 0;
    }
    highlight = &style->highlight;
    ui_read_float_attribute((void *)node, str_height_5, &style->height);
    ui_read_int_attribute(node, (s32)str_font_size_9, &style->fontSize);
    ui_read_color_attribute(node, (s32)str_line_color_8, &style->line);
    ui_read_color_attribute(node, (s32)str_highlight_line_color_6, highlight);
    ui_read_color_attribute(node, (s32)str_text_color_9, &style->text);
    ui_read_color_attribute(node, (s32)str_highlight_text_color_6, &style->highlightText);
    ui_read_color_attribute(node, (s32)str_fill_color_7, &style->fill);
    ui_read_color_attribute(node, (s32)str_highlight_fill_color_6, highlight);
    style->className = (const char *)xml_node_attribute((void *)node, str_class_11);
    id = web_ui_next_element_id[0]++;
    style->id = id;
    return 1;
}
