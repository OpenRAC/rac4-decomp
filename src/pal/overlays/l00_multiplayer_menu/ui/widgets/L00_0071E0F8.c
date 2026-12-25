#include "common.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

typedef struct Type1 {
    u8 pad00[4];
    u8 f4;
    u8 pad05[3];
    s32 f8;
} Type1;

typedef struct Type2 {
    u8 pad00[0x118];
    s32 f118;
} Type2;

extern char D_L00_00220DB0[];
extern char D_L00_003B1860[];
extern s32 libc_strlen(const char *);
extern const char *func_0045E850(s32);
extern void text_to_utf8_n_mp(s32, s32, s32);
extern s32 mp_menu_show_message_box(void *, s32, s32, s32, s32, s32, s32, f32);

/* Shows a server message box: copies the reply text (at most 0x3FF characters) when state +8 is
   2, replaces it with a stock string for codes 1 to 3, and for codes 2 and up also requests page
   0x1F. */
void func_L00_0071E0F8(Type2 *menu, Type1 *reply, const char *text) {
    s32 text_id;
    const char *message;

    if (reply->f8 != 2) {
        message = text;
        goto choose;
    }
    {
        s32 length = libc_strlen(text);
        char *buffer = D_L00_003B1860;

        if (length >= 0x400) {
            length = 0x3FF;
        }

        text_to_utf8_n_mp((s32)buffer, (s32)text, length);
        message = buffer;
    }

choose:
    switch (reply->f4) {
        case 1:
            text_id = 0x1B91;
            break;
        case 2:
            text_id = 0x1B92;
            break;
        case 3:
            text_id = 0x1B93;
            break;
        default:
            goto render;
    }
    message = func_0045E850(text_id);

render:
    mp_menu_show_message_box(menu, (s32)D_L00_00220DB0, (s32)message, 4, 0, 1, 0, 1.0f);
    if (reply->f4 >= 2) {
        menu->f118 = 0x1F;
    }
}
