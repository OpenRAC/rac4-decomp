/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u8 D_0016FF60[];
extern u8 image_tag_vtable[];
extern char D_0019D0F0[];
extern s32 func_01EF0550(s32 object, s32 pointer_word);
extern void assert_fail(char *arg0, s32 arg1);
extern void func_01EF3748(void *p);

/* Destroys an image tag: releases its texture and pixel buffer, restores the base vtable and
   frees the object when bit 0 of the flag is set. */
void func_01EF8434(u8 *tag, s32 flags)
{
    u8 *s0;
    s32 t;

    *(void **)(tag + 0xB0) = image_tag_vtable;
    s0 = *(u8 **)(*(u8 **)(tag + 0x80));
    if (s0 == 0) {
        assert_fail(D_0019D0F0, 0x33);
    }
    t = *(s32 *)s0;
    t = *(s32 *)(t + 0x94);
    ((void (*)(u8 *, s32))t)(s0, *(s32 *)(tag + 0x140));
    t = *(s32 *)(tag + 0x16C);
    if (t != 0) {
        func_01EF0550(*(s32 *)(*(u8 **)(tag + 0x80) + 8), t);
        *(s32 *)(tag + 0x16C) = 0;
    }
    *(void **)(tag + 0xB0) = D_0016FF60;
    if (flags & 1) {
        func_01EF3748(tag);
    }
}
