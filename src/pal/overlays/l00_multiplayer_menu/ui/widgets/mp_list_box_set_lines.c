/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "core_string.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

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
extern void font_select(s32);
extern s32 font_string_width(const u8 *, s32, f32);
extern f32 mp_layout_screen_width;

/* Copy and trim list labels, shortening overlong labels to fit the widget. */
s32 mp_list_box_set_lines(List *list, s32 count, const char **labels)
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

            font_select(list->font == 2);
            line = list->text[i];
            length = libc_strlen((char *)line);
            width = font_string_width(line, libc_strlen((char *)line), list->scale) * (1.0f / mp_layout_screen_width);
            if (list->width < width) {
                do {
                    list->text[i][length - 1] = '.';
                    list->text[i][length] = '.';
                    list->text[i][length + 1] = '.';
                    list->text[i][length + 2] = 0;
                    length--;
                    width = font_string_width(line, libc_strlen((char *)line), list->scale) * (1.0f / mp_layout_screen_width);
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
