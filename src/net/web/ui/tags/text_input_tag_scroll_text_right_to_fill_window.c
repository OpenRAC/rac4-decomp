/* cflags: @ee296 @eeas -Os -mno-split-addresses -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Srch Srch;
typedef struct {
    u8 pad0[0x7C];
    f32 (*metric)(Srch *, s32, s32);
} SrchVt;
struct Srch {
    u8 pad0[0xB0];
    SrchVt *vt;
    u8 padB4[0xB8 - 0xB4];
    u8 rng[0x2C0 - 0xB8];
    s32 total;
    u8 pad2C4[0x2DC - 0x2C4];
    s32 lo;
    s32 hi;
    u8 pad2E4[0x4E4 - 0x2E4];
    f32 limit;
};

extern s32 D_0016E5B8;
extern char str_text_input_tag_scroll_text_right[];
extern char str_text_input_tag_scroll_text_right_2[];
extern char str_text_input_tag_scroll_text_right_3[];

extern s32 utf8_prev_char_offset(void *, s32);
extern void func_01EFC7B4(f32, char *, s32, s32, void *);

/* Scrolls the visible window of a text input so the text fills the box up to the end of the
   string, either jumping or one character at a time. */
void text_input_tag_scroll_text_right_to_fill_window(Srch *tag) {
    f32 width;
    void *r;

    if (tag->total != tag->lo || tag->total <= 0) {
        return;
    }
    if (D_0016E5B8 != 0) {
    lo_loop:
        r = tag->rng;
        tag->lo = utf8_prev_char_offset(r, tag->lo);
        width = tag->vt->metric(tag, tag->lo, tag->total);
        func_01EFC7B4(width, str_text_input_tag_scroll_text_right, tag->lo, tag->total, r);
        if (width < tag->limit && tag->lo > 0) {
            goto lo_loop;
        }
    hi_loop:
        tag->hi = utf8_prev_char_offset(r, tag->hi);
        width = tag->vt->metric(tag, tag->lo, tag->hi);
        func_01EFC7B4(width, str_text_input_tag_scroll_text_right_2, tag->lo, tag->hi, r);
        if (tag->limit < width) {
            goto hi_loop;
        }
    } else {
        r = tag->rng;
        tag->lo = utf8_prev_char_offset(r, tag->total);
    hi2_loop:
        tag->hi = utf8_prev_char_offset(r, tag->hi);
        width = tag->vt->metric(tag, tag->lo, tag->hi);
        func_01EFC7B4(width, str_text_input_tag_scroll_text_right_3, tag->lo, tag->hi, r);
        if (tag->limit < width) {
            goto hi2_loop;
        }
    }
}
