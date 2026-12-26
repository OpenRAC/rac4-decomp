/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern s32 libc_strlen(u8 *);

/* Forwards a call through the object's vtable slot 4 with an extra computed argument. */
void web_renderer_draw_string(void **arg0, s32 arg1, f32 f0, f32 f1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, u8 *text, s32 arg7, s32 arg8, s32 arg9, s32 arg10) {
    void (*fn)(void *, s32, f32, f32, s32, u8 *, s32, s32, s32, s32);
    s32 length;

    length = libc_strlen(text);
    fn = (void (*)(void *, s32, f32, f32, s32, u8 *, s32, s32, s32, s32))((void **)*arg0)[4];
    fn(arg0, arg1, f0, f1, arg2, text, length, arg8, arg9, arg10);
}
