#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct Widget Widget;

typedef struct {
    u8 pad0[0x28];
    void (*set_label)(Widget *, s8 *);
} WidgetVtable;

struct Widget {
    u8 pad0[0x58];
    WidgetVtable *vtable;
};

typedef struct {
    u8 pad0[0xB0];
    Widget *keys[54];
    u8 pad188[0x26C - 0x188];
    s32 shift_layer;
    u8 pad270[0x358 - 0x270];
    s32 f358;
} MpKeyboard;

extern void *libc_memset(void *, s32, u32);
extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern const char *text_get(s32 id);
extern s32 menu_charset_find_glyph(s16 ch);

extern s16 mp_keyboard_layouts[][5];
extern s8 mp_keyboard_label_glyph_14_format[];
extern s8 D_00221298[];
extern s8 mp_keyboard_plain_label_format[];
extern s8 mp_keyboard_label_glyph_15_format[];
extern s8 mp_keyboard_label_glyph_11_format[];
extern s8 mp_keyboard_label_glyph_13_format[];

/* Sets the 47 key labels from table column a->f26C, then six formatted text labels on widgets 47..52. */
void mp_keyboard_update_key_labels(MpKeyboard *a)
{
    s8 buf[0x20];
    s32 i;
    s32 c;
    s8 *fmt;

    libc_memset(buf, 0, 0x20);
    for (i = 0; i < 47; i++) {
        c = menu_charset_find_glyph(mp_keyboard_layouts[i][a->shift_layer]);
        if (c & 0x8000) {
            buf[0] = c >> 8;
            buf[1] = c;
            buf[2] = 0;
        } else {
            buf[0] = c;
            buf[1] = 0;
        }
        a->keys[i]->vtable->set_label(a->keys[i], buf);
    }
    libc_sprintf(buf, mp_keyboard_label_glyph_14_format, text_get(0x11C4));
    a->keys[47]->vtable->set_label(a->keys[47], buf);
    libc_sprintf(buf, D_00221298, text_get(0x11C3));
    a->keys[48]->vtable->set_label(a->keys[48], buf);
    libc_sprintf(buf, mp_keyboard_plain_label_format, text_get(0x23D7));
    a->keys[49]->vtable->set_label(a->keys[49], buf);
    libc_sprintf(buf, mp_keyboard_label_glyph_15_format, text_get(0x11C2));
    a->keys[50]->vtable->set_label(a->keys[50], buf);
    if (a->f358 & 1) {
        fmt = mp_keyboard_plain_label_format;
    } else {
        fmt = mp_keyboard_label_glyph_11_format;
    }
    libc_sprintf(buf, fmt, text_get(0x1397));
    a->keys[51]->vtable->set_label(a->keys[51], buf);
    libc_sprintf(buf, mp_keyboard_label_glyph_13_format, text_get(0x1396));
    a->keys[52]->vtable->set_label(a->keys[52], buf);
}
