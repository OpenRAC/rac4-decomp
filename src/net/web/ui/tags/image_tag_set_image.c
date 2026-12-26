/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void libc_memcpy(u8 *, u8 *, s32);
extern s32 heap_alloc(s32, s32, s32, s32, s32);
extern void assert_fail(const char *, s32);
extern u8 str_image_tag_cpp[];

/* Copies downloaded pixel data into a new buffer kept by the image tag and uploads it through
   the drawer. */
void image_tag_set_image(void *tag, s32 data, s32 size) {
    void *drawer;
    s32 buffer;

    if (data == 0) {
        assert_fail(str_image_tag_cpp, 0xEE);
    }
    buffer = heap_alloc(*(s32 *)((u8 *)*(void **)((u8 *)tag + 0x80) + 8), size, 4, 0xEF, (s32)str_image_tag_cpp);
    *(s32 *)((u8 *)tag + 0x16C) = buffer;
    if (buffer == 0) {
        assert_fail(str_image_tag_cpp, 0xF0);
    }
    libc_memcpy((u8 *)*(s32 *)((u8 *)tag + 0x16C), (u8 *)data, size);
    drawer = *(void **)*(void **)((u8 *)tag + 0x80);
    if (drawer == NULL) {
        assert_fail(str_image_tag_cpp, 0xF4);
    }
    (*(void (**)(void *, s32, s32, s32, f32, f32, s32, s32, s32))((u8 *)*(void **)drawer + 0x8C))(
        drawer, *(s32 *)((u8 *)tag + 4), *(s32 *)((u8 *)tag + 0x16C), *(s32 *)((u8 *)tag + 0x15C),
        *(f32 *)((u8 *)tag + 0x168), *(f32 *)((u8 *)tag + 0x168),
        *(s32 *)((u8 *)tag + 0x160), *(s32 *)((u8 *)tag + 0x154), *(s32 *)((u8 *)tag + 0x158));
}
