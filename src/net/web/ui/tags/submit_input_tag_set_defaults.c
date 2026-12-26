/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    char _p0[0x10];
    s32 is_selectable;
    char _p14[0x18];
    s32 line_color;
    s32 fill_color;
    char _p34[0x4];
    char tag_name[0x7C];
    s32 font_size;
    s32 alignment;
    s32 label[0x20];
    s32 display_length;
    char _p140[0x4];
    s32 text_color;
    s32 highlight_fill_color;
    s32 highlight_line_color;
    s32 highlight_text_color;
} SubmitInputTag;
extern void web_copy_string(char *, char *, s32);
extern void libc_memset(void *, s32, s32);
extern void *memcpy(void *, const void *, unsigned int);
extern char str_submit_input_tag[];
extern s32 str_submit[];
/* Sets a submit button's defaults: tag name, the label "Submit" and its colors. */
void submit_input_tag_set_defaults(SubmitInputTag *tag) {
    web_copy_string(tag->tag_name, str_submit_input_tag, 0x40);
    libc_memset(tag->label, 0, 0x80);
    memcpy(tag->label, str_submit, 7);
    tag->font_size = 0xE;
    tag->alignment = 1;
    tag->display_length = 0;
    tag->fill_color = 0xFF000000;
    tag->line_color = -1;
    tag->highlight_line_color = 0xFF000000;
    tag->text_color = -1;
    tag->highlight_fill_color = -0x100;
    tag->highlight_text_color = 0xFF000000;
    tag->is_selectable = 1;
}
