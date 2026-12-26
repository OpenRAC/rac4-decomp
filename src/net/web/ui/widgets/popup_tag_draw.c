/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void assert_fail(char *arg0, s32 arg1);
extern char str_popup_tag_cpp[];

/* Reports a missing object, then calls the object's method at +0x58 with fields of arg0. */
void popup_tag_draw(void *arg0) {
    void **temp_s1;

    temp_s1 = **(void ****)((u8 *)arg0 + 0x80);
    if (!temp_s1) {
        assert_fail(str_popup_tag_cpp, 0x27);
    }
    if (!*(void **)arg0) {
        assert_fail(str_popup_tag_cpp, 0x28);
    }
    ((void (*)(void *, f32, f32, f32, f32, s32, s32, s32))((void **)*temp_s1)[22])(
        temp_s1,
        *(f32 *)((u8 *)arg0 + 0x18),
        *(f32 *)((u8 *)arg0 + 0x1C),
        *(f32 *)((u8 *)arg0 + 0x24),
        *(f32 *)((u8 *)arg0 + 0x28),
        *(s32 *)((u8 *)arg0 + 0x2C),
        *(s32 *)((u8 *)arg0 + 0x30),
        *(s32 *)((u8 *)arg0 + 0xA0));
}
