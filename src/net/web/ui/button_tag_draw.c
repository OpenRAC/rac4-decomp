/* cflags: @ee296 -O2 -G0 -mno-split-addresses -Wa,-mips4 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 libc_strlen(u8 *);
extern s32 web_text_truncate_to_width(s32, s32, s32, f32);
extern void assert_fail(char *arg0, s32 arg1);
extern char str_button_tag_cpp[];

typedef s32 (*Fn)(void *, s32, s32, s32, s32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32);

/* Draw method: passes the widget's position, size, colors and text to the renderer's text
   method, using the focused colors when it has focus and fitting the text to a width when one is
   set. */
void button_tag_draw(char *widget)
{
    s32 *renderer = **(s32 ***)(widget + 0x80);
    u8 *text;
    s32 length;
    s32 a2, a3, t0;
    f32 max_width;
    char *f;

    if (renderer == 0) {
        assert_fail(str_button_tag_cpp, 0xDC);
    }
    if (*(s32 *)widget == 0 || (s32)widget == -0xDC) {
        assert_fail(str_button_tag_cpp, 0xDD);
    }
    text = (u8 *)(widget + 0xDC);
    length = libc_strlen(text);
    max_width = *(f32 *)(widget + 0xBC);
    if (0.0f < max_width && *(s32 *)(widget + 0xC4) != 0) {
        length = web_text_truncate_to_width((s32)renderer, (s32)text, *(s32 *)(widget + 0xB4), max_width);
    }
    f = *(char **)(widget + 0xB0);
    f = *(char **)(f + 0x20);
    if (((s32 (*)(void *))f)(widget) != 0) {
        a3 = *(s32 *)(widget + 0xD0);
        a2 = *(s32 *)(widget + 0xD4);
        t0 = *(s32 *)(widget + 0xD8);
    } else {
        a3 = *(s32 *)(widget + 0x30);
        a2 = *(s32 *)(widget + 0x2C);
        t0 = *(s32 *)(widget + 0xCC);
    }
    ((Fn)(*(s32 **)renderer)[7])(renderer, *(s32 *)(widget + 4), a2, a3, t0,
                           *(f32 *)(widget + 0x18), *(f32 *)(widget + 0x1C), *(f32 *)(widget + 0x20),
                           *(f32 *)(widget + 0x24), *(f32 *)(widget + 0x28),
                           *(s32 *)(widget + 8), (s32)text, length,
                           *(s32 *)(widget + 0xB4), *(s32 *)(widget + 0xB8), *(s32 *)(widget + 0xA0), *(s32 *)(widget + 0xC4));
}
