/* cflags: @ee296 -Os -G0 -Wa,-mips4 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern void libc_memcpy(u8 *, u8 *, s32);
extern void libc_memset(void *, s32, s32);
extern s32 text_area_tag_next_break(void *, char *, s32 *, s32 *, s32 *);
extern void text_area_tag_set_line_end(u8 *p, s32 x, s32 *out);
extern s32 text_area_tag_break_line(void *, s32);
extern f32 text_area_tag_measure_range(u8 *a0, s32 a1, u8 *a2, s32 a3, s32 a4);

typedef struct {
    u8 pad0[0x80];
    void **context;
    u8 pad84[0x54];
    s32 fD8;
    u8 padDC[0x30];
    f32 line_width;
    f32 max_line_width;
} TextAreaTag;

/* Splits the text into lines no wider than the box, breaking at line ends and where the width
   runs out. Returns the number of lines. */
s32 text_area_tag_wrap_lines(TextAreaTag *tag, char *text, s32 *position) {
    s32 range[2];
    u8 word[0x80];
    s32 lines;
    void *drawer;
    s32 tok;
    f32 width;

    lines = 1;
    range[0] = 0;
    drawer = *tag->context;
    range[1] = 0;
    while ((tok = text_area_tag_next_break(tag, text, &range[0], &range[1], position)) > 0) {
        libc_memset(word, 0, 0x80);
        libc_memcpy(word, (u8 *)(text + range[0]), range[1] - range[0]);
        word[range[1] - range[0]] = 0;
        width = tag->line_width + text_area_tag_measure_range((u8 *)tag, (s32)drawer, (u8 *)text, range[0], range[1]);
        if (width > tag->max_line_width) {
            text_area_tag_set_line_end((u8 *)tag, range[0], position);
            if (text_area_tag_break_line(tag, *position) != 0) {
                lines++;
            } else {
                tag->fD8 = *position;
                return lines;
            }
        } else if (tok == 2 || tok == 3) {
            if (text_area_tag_break_line(tag, *position) != 0) {
                if (tok != 3) {
                    (*position)++;
                }
                if (text[*position] != 0) {
                    lines++;
                }
            } else {
                tag->fD8 = *position;
                return lines;
            }
        } else {
            tag->line_width = width;
        }
    }
    tag->fD8 = *position;
    return lines;
}
