/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "core_string.h"
#include "names/pal/core.h"

typedef struct {
    u8 pad0[0x50];
    s32 fit;
    f32 width;
    u8 pad58[0x85C - 0x58];
    s32 count;
    u8 text[256][256];
    u8 pad10860[0x200];
    s32 selected;
    s32 previous;
    u8 pad10A68[0x10E90 - 0x10A68];
    s32 font;
    f32 scale;
} List;

extern char *libc_strncpy(char *, const char *, u32);
extern void func_00454B68(s32);
extern s32 func_00454F98(const u8 *, s32, f32);
extern f32 D_002204A4;

/* Copy and trim list labels, shortening overlong labels to fit the widget. */
s32 func_L00_00717858(List *list, s32 count, const char **labels)
{
    s32 i;
    s32 n;
    s32 length;
    f32 width;

    list->count = count;
    if (count > 256) {
        list->count = 256;
    }
    for (i = 0; i < list->count; i++) {
        if (labels[i]) {
            libc_strncpy((char *)list->text[i], labels[i], 256);
            list->text[i][255] = 0;
        } else {
            list->text[i][0] = 0;
        }
        n = libc_strlen((char *)list->text[i]);
        if (n > 0) {
            n--;
            while (list->text[i][n] == ' ' && list->text[i][n - 1] != 0x80) {
                n--;
            }
            list->text[i][n + 1] = 0;
        }
        if (list->fit) {
            u8 *line;

            func_00454B68(list->font == 2);
            line = list->text[i];
            length = libc_strlen((char *)line);
            width = func_00454F98(line, libc_strlen((char *)line), list->scale) * (1.0f / D_002204A4);
            if (list->width < width) {
                do {
                    list->text[i][length - 1] = '.';
                    list->text[i][length] = '.';
                    list->text[i][length + 1] = '.';
                    list->text[i][length + 2] = 0;
                    length--;
                    width = func_00454F98(line, libc_strlen((char *)line), list->scale) * (1.0f / D_002204A4);
                } while (list->width < width);
            }
        }
    }
    if (list->count > 0) {
        list->selected = 0;
    } else {
        list->selected = -1;
    }
    list->previous = list->selected;
    return list->count;
}
