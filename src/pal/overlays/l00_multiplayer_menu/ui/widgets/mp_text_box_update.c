/* cflags: -mvu0-use-vf0-vf6 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[4];
    s32 type;
    u8 pad08[0x14 - 0x08];
    s32 frame;
    u8 pad18[0x68 - 0x18];
    s32 count;
    s32 handles[64];
    char shown[32][0x50];
    s32 total;
    s32 top;
    u8 padB74[4];
    char *text;
    char buffer[0x400];
    s32 size;
} TextBox;

extern s32 font_decode_char(const u8 *, s32, s32 *);
extern s32 ui_color_pulse_mp(u32, u32, s32, s32, s32, s32);
extern s32 gui_element_set_flags_level(s32, s32, s32);
extern s32 gui_element_set_text_level_pal(s32, char *);
extern s32 gui_element_set_color_level_pal(s32, u32);
extern s32 gui_element_set_font_level(s32, s32);
extern char *libc_strncpy(char *, const char *, u32);
extern s32 libc_strlen(const char *);
extern char *libc_strcpy(char *, const char *);

/* Scrolls a text box: colours its rows and fills them with the lines from the top line on. */
void mp_text_box_update(TextBox *box) {
    char line[0x50];
    s32 kind = 0;
    char *start, *text;
    s32 color;
    s32 i;
    s32 na, nb;
    s32 width;

    if (box->type == 0) {
        return;
    }
    if (box->total - box->count < box->top) {
        box->top = box->total - box->count;
    }
    if (box->top < 0) {
        box->top = 0;
    }
    color = 0x80D6CBBE;
    if (box->type == 3) {
        color = 0x80808080;
    } else if (box->type == 5) {
        color = ui_color_pulse_mp(0x80D6CBBE, 0x66A6BEFA, 0x25, 1, 0, 1);
    } else if (box->type == 6) {
        color = 0x66A6BEFA;
    }
    if (box->frame != 0) {
        gui_element_set_flags_level(box->frame, 1, 0);
    }
    for (na = 0; na < box->count; na++) {
        gui_element_set_font_level(box->handles[na], 2);
    }
    if (box->total == 0) {
        for (nb = 0; nb < box->count; nb++) {
            gui_element_set_flags_level(box->handles[nb], 1, 0);
        }
    } else {
        start = box->text ? box->text : box->buffer;
        text = start;
        for (i = 0; i < box->top; i++) {
            u32 length;

            {
                u32 at;
                libc_strncpy(line, text, 0x4F);
                line[0x4F] = 0;
                length = libc_strlen(line);
                for (at = 0; at < length; at++) {
                    width = font_decode_char((u8 *)line, at, &kind);
                    if (kind == 1 || kind == 10 || kind == 13) {
                        line[at] = 0;
                        length = at;
                        break;
                    }
                    at += width;
                }
            }
            text += length;
            if (text < start + box->size - 1) {
                s32 first = 0;
                s32 second = 0;
                s32 step = font_decode_char((u8 *)text, 0, &first) + 1;
                if (text + step < start + box->size - 1) {
                    font_decode_char((u8 *)text, step, &second);
                    if ((first == 10 && second == 13) || (first == 13 && second == 10)) {
                        text++;
                    }
                }
            }
            text++;
        }
        for (i = 0; i < box->count; i++) {
            gui_element_set_color_level_pal(box->handles[i], color);
            if (box->top + i < box->total) {
                u32 length;

                {
                    u32 at;
                    libc_strncpy(line, text, 0x4F);
                    line[0x4F] = 0;
                    length = libc_strlen(line);
                    for (at = 0; at < length; at++) {
                        width = font_decode_char((u8 *)line, at, &kind);
                        if (kind == 1 || kind == 10 || kind == 13) {
                            line[at] = 0;
                            length = at;
                            break;
                        }
                        at += width;
                    }
                }
                text += length;
                libc_strcpy(box->shown[i], line);
                gui_element_set_text_level_pal(box->handles[i], box->shown[i]);
                gui_element_set_flags_level(box->handles[i], 1, 1);
                if (text < start + box->size - 1) {
                    s32 first = 0;
                    s32 second = 0;
                    s32 step = font_decode_char((u8 *)text, 0, &first) + 1;
                    if (text + step < start + box->size - 1) {
                        font_decode_char((u8 *)text, step, &second);
                        if ((first == 10 && second == 13) || (first == 13 && second == 10)) {
                            text++;
                        }
                    }
                }
                text++;
            } else {
                gui_element_set_flags_level(box->handles[i], 1, 0);
            }
        }
    }
}
