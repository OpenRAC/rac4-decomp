#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    /* 0x00 */ u8 unk0[0x1C];
    /* 0x1C */ f32 scale;
} TextStyle;

typedef struct {
    /* 0x000 */ u8 unk0[0x60];
    /* 0x060 */ f32 width;
    /* 0x064 */ u8 unk64[8];
    /* 0x06C */ s32 handle;
    /* 0x070 */ u8 unk70[0xAFC];
    /* 0xB6C */ s32 lines;
    /* 0xB70 */ u8 unkB70[8];
    /* 0xB78 */ u8 *source;
    /* 0xB7C */ u8 text[0x400];
    /* 0xF7C */ s32 length;
} TextBox;

extern f32 mp_layout_screen_width;
extern s32 libc_strlen(u8 *);
extern s32 font_decode_char(const u8 *text, s32 position, s32 *glyph);
extern s32 font_string_width(const u8 *text, s32 length, f32 scale);
extern void text_copy_bounded_wide_safe(u8 *dst, const u8 *src, s32 size);
extern s32 font_get_scale_rounding_level(void);
extern void font_set_scale_rounding_level(s32);
extern s32 gui_element_get_alignment_level(s32, s32, u8 *);
extern TextStyle *gui_element_find_level(s32);
extern s32 text_truncate_to_width(TextBox *, u8 *, s32, f32);
extern void mp_text_box_insert_space(TextBox *, u8 *, s32, s32, s32);

/* Wraps the box's text into lines that fit its width: a line that is too wide is broken at its last space, or split with a space put in, and the number of lines is stored in the box. */
void mp_text_box_wrap_lines(TextBox *box) {
    u8 font[0x10];
    u8 buf[0x50];
    s32 glyph[1];
    s32 first[1];
    s32 second[1];
    s32 saved;
    u8 *text;
    u8 *p;
    TextStyle *style;
    f32 scale;
    s32 limit;
    s32 lines;
    s32 space;
    s32 i;
    s32 n;
    /* FAKEMATCH: the byte 1 goes through a variable that is set in both arms. With a literal, loop.c joins the four 1s of the
     * loop in one register outside it, and reload then makes it again in other registers than the disc's. */
    u8 mark;

    glyph[0] = 0;
    text = box->source;
    if (text == NULL) {
        text = box->text;
    }
    for (i = 0; i < box->length; i++) {
        n = font_decode_char(text, i, glyph);
        if (glyph[0] == 1) {
            text[i] = 0x20;
        }
        i += n;
    }
    scale = 1.0f;
    style = gui_element_find_level(box->handle);
    saved = font_get_scale_rounding_level();
    font[0] = 0;
    gui_element_get_alignment_level(box->handle, 2, font);
    font_set_scale_rounding_level(font[0]);
    if (style != NULL) {
        scale = style->scale;
    }
    lines = 0;
    limit = (s32)(box->width * mp_layout_screen_width) - 3;
    for (p = text; p < text + box->length;) {
        u32 length;
        s32 cut = 0;
        u32 j;

        text_copy_bounded_wide_safe(buf, p, 0x4F);
        buf[0x4F] = 0;
        length = libc_strlen(buf);
        for (j = 0; j < length; j++) {
            n = font_decode_char(buf, j, glyph);
            if (glyph[0] == 10 || glyph[0] == 13) {
                buf[j] = 0; length = j;
                break;
            }
            j += n;
        }
        while (length > 0 && limit > 0) {
            if (limit >= font_string_width(buf, length, scale)) {
                break;
            }
            length--;
            buf[length] = 0;
            cut = 1;
            if (length > 0 && (buf[length - 1] & 0x80)) {
                length--;
                buf[length] = 0;
            }
        }
        if (cut == 1) {
            if (p[length] != 0x20) {
                space = -1;
                for (j = 0; j < length; j++) {
                    s32 extra = font_decode_char(buf, j, glyph);
                    if (glyph[0] == 0x20) {
                        space = j;
                    }
                    j += extra;
                }
                length = space + 1;
                if (length != 0) {
                    length = space;
                    buf[length] = 0;
                    mark = 1;
                    p[length] = mark;
                } else {
                    s32 kept = text_truncate_to_width(box, buf, limit, scale);
                    mp_text_box_insert_space(box, box->text, p - text, 0x400, kept);
                    if (box->length < 0x400) {
                        box->length++;
                    }
                }
            } else {
                mark = 1;
                p[length] = mark;
            }
        }
        p += length;
        if (p < text + box->length - 1) {
            s32 next;
            first[0] = 0;
            second[0] = 0;
            next = font_decode_char(p, 0, first) + 1;
            if (p + next < text + box->length - 1) {
                font_decode_char(p, next, second);
                if ((first[0] == 10 && second[0] == 13) || (first[0] == 13 && second[0] == 10)) {
                    p++;
                }
            }
        }
        if (*p == 1 || *p == 10 || *p == 13) {
            p++;
        }
        lines++;
    }
    font_set_scale_rounding_level(saved);
    box->lines = lines;
}
