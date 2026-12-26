/* cflags: @ee296 @eeas -Os -G0 -mno-split-addresses */
#include "common.h"
#include "network_registration.h"
#include "network_diagnostic.h"
#include "network_allocator.h"
#include "core_string.h"
#include "pal/net_text_layout.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 display;
    s32 f4;
    s32 arena;
} Resources;

typedef struct {
    s32 source;
    u8 pad04[0xC];
    s32 selectable;
    u8 pad14[0x10];
    f32 width, height;
    s32 lineColor, fillColor;
    u8 pad34[0x4C];
    Resources *resources;
    u8 pad84[0x14];
    s32 defaultText;
    s32 f9C, style;
    u8 padA4[0xC];
    void *table;
    s8 *text;
    s32 capacity, maxLines;
    u8 padC0[0x14];
    s32 fD4;
    u8 padD8[0x18];
    s32 scroll_line, fF4, fF8, fFC;
    s32 visibleLines;
    u8 pad104[0xC];
    f32 textWidth;
    s32 f114;
    NetTextLine *lines;
    s32 f11C, f120, blinkCursor, f128;
    s32 textColor, highlightFill, highlightLine, highlightText;
    s32 editable;
    s8 *href;
    s32 fontSize;
    u8 pad148[0x10];
    f32 scrollWidth, scrollHeight;
    s32 f160;
    f32 lineSpacing;
    s32 f168;
    f32 leftPad, topPad;
    s32 f174, f178;
    NetworkRegistry *registry;
    s32 f180, submit_as_encrypted, required_for_post, multi_color;
} TextArea;

extern void ui_widget_init(void *, s32, s32);
extern void text_area_tag_set_defaults(void *);
extern s32 ui_read_color_attribute(s32, s32, s32 *);
extern s32 ui_read_int_attribute(s32, s32, s32 *);
extern s32 ui_read_float_attribute(void *, const u8 *, f32 *);
extern void *libc_memset(void *, s32, u32);
extern void text_area_tag_clear_text(void *);
extern s32 xml_node_attribute(void *, const u8 *);
extern void html_decode_in_place(s8 *);
extern s32 xml_node_has_children(void *);
extern s32 xml_node_first_child(void *);
extern s32 xml_node_value(void *);
extern void text_area_tag_set_text(u8 *, u8 *);
extern s32 ui_read_bool_attribute(s32, s32, s32 *);
extern s32 ui_read_string_attribute(s32, void *, void *);
extern s32 web_get_manager(void);
extern void web_manager_dispatch_event(void *, s32, s32);
extern s32 xml_node_parent(s32 *);
extern void text_area_tag_join_form(NetworkRegistrantCC *, void *, void **);
extern u8 text_area_tag_vtable[];
extern char str_text_area_tag_cpp[];
extern u8 str_fill_color_4[];
extern u8 str_line_color_5[];
extern u8 str_text_color_4[];
extern u8 str_highlight_fill_color_3[];
extern u8 str_highlight_line_color_3[];
extern u8 str_highlight_text_color_3[];
extern u8 str_font_size_4[];
extern u8 str_line_spacing[];
extern u8 str_left_pad_value[];
extern u8 str_top_pad_value[];
extern u8 str_scroll_bar_width[];
extern u8 str_scroll_bar_height[];
extern u8 str_lines_visible[];
extern u8 str_max_length[];
extern u8 str_max_lines[];
extern u8 str_readonly[];
extern u8 str_editable[];
extern char str_false_4[];
extern char str_true_4[];
extern u8 str_blink_cursor[];
extern u8 str_href_6[];
extern u8 str_default_text_entry[];
extern u8 str_class_6[];
extern u8 str_submit_as_encrypted_2[];
extern u8 str_required_for_post_2[];
extern u8 str_multi_color_text_area[];

/* Set up text area dimensions, storage, edit options and registration. */
void text_area_tag_init(void *object, s32 source, s32 entries, s32 layout)
{
    TextArea *p = object;
    char *readOnly, *editable, *blink;

    ui_widget_init(p, source, layout);
    p->table = text_area_tag_vtable;
    if (!source || !entries)
        assert_fail(str_text_area_tag_cpp, 0x5B);
    text_area_tag_set_defaults(p);
    ui_read_color_attribute(p->source, (s32)str_fill_color_4, &p->fillColor);
    ui_read_color_attribute(p->source, (s32)str_line_color_5, &p->lineColor);
    ui_read_color_attribute(p->source, (s32)str_text_color_4, &p->textColor);
    ui_read_color_attribute(p->source, (s32)str_highlight_fill_color_3, &p->highlightFill);
    ui_read_color_attribute(p->source, (s32)str_highlight_line_color_3, &p->highlightLine);
    ui_read_color_attribute(p->source, (s32)str_highlight_text_color_3, &p->highlightText);
    ui_read_int_attribute(p->source, (s32)str_font_size_4, &p->fontSize);
    ui_read_float_attribute((void *)p->source, str_line_spacing, &p->lineSpacing);
    ui_read_float_attribute((void *)p->source, str_left_pad_value, &p->leftPad);
    ui_read_float_attribute((void *)p->source, str_top_pad_value, &p->topPad);
    ui_read_float_attribute((void *)p->source, str_scroll_bar_width, &p->scrollWidth);
    p->textWidth = p->width - p->scrollWidth - 10.0f - p->leftPad;
    ui_read_float_attribute((void *)p->source, str_scroll_bar_height, &p->scrollHeight);
    ui_read_int_attribute(p->source, (s32)str_lines_visible, &p->visibleLines);
    ui_read_int_attribute(p->source, (s32)str_max_length, &p->capacity);
    ui_read_int_attribute(p->source, (s32)str_max_lines, &p->maxLines);
    ++p->capacity;
    p->text = heap_alloc(p->resources->arena, p->capacity, 0, 0x85, str_text_area_tag_cpp);
    if (!p->text)
        assert_fail(str_text_area_tag_cpp, 0x86);
    libc_memset(p->text, 0, p->capacity);
    p->lines = heap_alloc(p->resources->arena, (p->maxLines + 1) * sizeof(NetTextLine), 0, 0x8A, str_text_area_tag_cpp);
    if (!p->lines)
        assert_fail(str_text_area_tag_cpp, 0x8B);
    text_area_tag_clear_text(p);
    readOnly = (char *)xml_node_attribute((void *)source, str_readonly);
    editable = (char *)xml_node_attribute((void *)source, str_editable);
    if (readOnly) {
        if (editable)
            assert_fail(str_text_area_tag_cpp, 0x96);
        if (!libc_strcmp(readOnly, str_false_4)) {
            p->editable = 1;
            p->selectable = 1;
        } else {
            p->editable = 0;
        }
    } else if (editable) {
        if (!libc_strcmp(editable, str_true_4)) {
            p->editable = 1;
            p->selectable = 1;
        } else {
            p->editable = 0;
        }
    }
    blink = (char *)xml_node_attribute((void *)source, str_blink_cursor);
    if (blink) {
        if (libc_strcmp(blink, str_true_4) == 0)
            p->blinkCursor = 1;
        else
            p->blinkCursor = 0;
    }
    p->href = (s8 *)xml_node_attribute((void *)p->source, str_href_6);
    if (p->href)
        html_decode_in_place(p->href);
    if (xml_node_has_children((void *)p->source))
        text_area_tag_set_text((u8 *)p, (u8 *)xml_node_value((void *)xml_node_first_child((void *)p->source)));
    if (!p->editable) {
        NetTextContext *viewport = object;

        viewport->fF0 = viewport->fF4 = viewport->fD4 = 0;
        text_area_tag_update_cursor(viewport, (s32)viewport->f80->f0);
    }
    if (!p->text)
        assert_fail(str_text_area_tag_cpp, 0xE1);
    html_decode_in_place(p->text);
    ui_read_bool_attribute(p->source, (s32)str_default_text_entry, &p->defaultText);
    ui_read_string_attribute(p->source, str_class_6, &p->style);
    web_manager_dispatch_event((void *)web_get_manager(), 13, (s32)p);
    p->scrollHeight = p->height;
    if (!ui_read_bool_attribute(p->source, (s32)str_submit_as_encrypted_2, &p->submit_as_encrypted))
        p->submit_as_encrypted = 0;
    if (!ui_read_bool_attribute(p->source, (s32)str_required_for_post_2, &p->required_for_post))
        p->required_for_post = 0;
    if (!ui_read_bool_attribute(p->source, (s32)str_multi_color_text_area, &p->multi_color))
        p->multi_color = 0;
    text_area_tag_join_form((NetworkRegistrantCC *)p, (void *)xml_node_parent((s32 *)p->source), (void **)entries);
}
