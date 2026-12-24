/* cflags: -mvu0-use-vf0-vf6 */
#include "common.h"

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

extern s32 func_00454258(const u8 *, s32, s32 *);
extern s32 func_L00_005E6358(u32, u32, s32, s32, s32, s32);
extern s32 func_L00_0069CC48(s32, s32, s32);
extern s32 func_L00_0069D318(s32, char *);
extern s32 func_L00_0069D408(s32, u32);
extern s32 func_L00_0069D6C0(s32, s32);
extern char *func_0011AFC8(char *, const char *, u32);
extern s32 func_0011AB04(const char *);
extern char *func_0011A9EC(char *, const char *);

/* Scrolls a text box: colours its rows and fills them with the lines from the top line on. */
void func_L00_00715B30(TextBox *box) {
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
        color = func_L00_005E6358(0x80D6CBBE, 0x66A6BEFA, 0x2D, 1, 0, 1);
    } else if (box->type == 6) {
        color = 0x66A6BEFA;
    }
    if (box->frame != 0) {
        func_L00_0069CC48(box->frame, 1, 0);
    }
    for (na = 0; na < box->count; na++) {
        func_L00_0069D6C0(box->handles[na], 2);
    }
    if (box->total == 0) {
        for (nb = 0; nb < box->count; nb++) {
            func_L00_0069CC48(box->handles[nb], 1, 0);
        }
    } else {
        start = box->text ? box->text : box->buffer;
        text = start;
        for (i = 0; i < box->top; i++) {
            u32 length;

            {
                u32 at;
                func_0011AFC8(line, text, 0x4F);
                line[0x4F] = 0;
                length = func_0011AB04(line);
                for (at = 0; at < length; at++) {
                    width = func_00454258((u8 *)line, at, &kind);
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
                s32 step = func_00454258((u8 *)text, 0, &first) + 1;
                if (text + step < start + box->size - 1) {
                    func_00454258((u8 *)text, step, &second);
                    if ((first == 10 && second == 13) || (first == 13 && second == 10)) {
                        text++;
                    }
                }
            }
            text++;
        }
        for (i = 0; i < box->count; i++) {
            func_L00_0069D408(box->handles[i], color);
            if (box->top + i < box->total) {
                u32 length;

                {
                    u32 at;
                    func_0011AFC8(line, text, 0x4F);
                    line[0x4F] = 0;
                    length = func_0011AB04(line);
                    for (at = 0; at < length; at++) {
                        width = func_00454258((u8 *)line, at, &kind);
                        if (kind == 1 || kind == 10 || kind == 13) {
                            line[at] = 0;
                            length = at;
                            break;
                        }
                        at += width;
                    }
                }
                text += length;
                func_0011A9EC(box->shown[i], line);
                func_L00_0069D318(box->handles[i], box->shown[i]);
                func_L00_0069CC48(box->handles[i], 1, 1);
                if (text < start + box->size - 1) {
                    s32 first = 0;
                    s32 second = 0;
                    s32 step = func_00454258((u8 *)text, 0, &first) + 1;
                    if (text + step < start + box->size - 1) {
                        func_00454258((u8 *)text, step, &second);
                        if ((first == 10 && second == 13) || (first == 13 && second == 10)) {
                            text++;
                        }
                    }
                }
                text++;
            } else {
                func_L00_0069CC48(box->handles[i], 1, 0);
            }
        }
    }
}
