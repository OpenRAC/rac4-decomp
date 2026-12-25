/* cflags: -G0 */
#include "common.h"
#include "names/net.h"

extern s32 text_input_tag_draw_text(u8 *, u8 *);

/* Draws a text input tag showing its own value. */
s32 text_input_tag_draw(u8 *tag) {
    return text_input_tag_draw_text(tag, tag + 0xB8);
}
