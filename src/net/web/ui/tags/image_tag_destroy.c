/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u8 ui_widget_base_vtable[];
extern u8 image_tag_vtable[];
extern char str_image_tag_cpp[];
extern s32 heap_free(s32 object, s32 pointer_word);
extern void assert_fail(char *arg0, s32 arg1);
extern void ui_widget_delete(void *p);

/* Destroys an image tag: releases its texture and pixel buffer, restores the base vtable and
   frees the object when bit 0 of the flag is set. */
void image_tag_destroy(u8 *tag, s32 flags)
{
    u8 *s0;
    s32 t;

    *(void **)(tag + 0xB0) = image_tag_vtable;
    s0 = *(u8 **)(*(u8 **)(tag + 0x80));
    if (s0 == 0) {
        assert_fail(str_image_tag_cpp, 0x33);
    }
    t = *(s32 *)s0;
    t = *(s32 *)(t + 0x94);
    ((void (*)(u8 *, s32))t)(s0, *(s32 *)(tag + 0x140));
    t = *(s32 *)(tag + 0x16C);
    if (t != 0) {
        heap_free(*(s32 *)(*(u8 **)(tag + 0x80) + 8), t);
        *(s32 *)(tag + 0x16C) = 0;
    }
    *(void **)(tag + 0xB0) = ui_widget_base_vtable;
    if (flags & 1) {
        ui_widget_delete(tag);
    }
}
