/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void assert_fail(const char *, s32);
extern s32 str_list_box_tag_cpp[];

/* Stores item in slot index of the list at 0xC0 after range checks. */
s32 list_box_tag_set_item(void *list, s32 item, s32 index) {
    u8 *a = (u8 *)list;
    s32 *slot;
    s32 off;

    if (*(s32 *)(a + 0x258) == 0) {
        return 0;
    }
    if (*(s32 *)(a + 0x250) >= 0x65) {
        assert_fail((const char *)str_list_box_tag_cpp, 0x1A0);
    }
    if (*(s32 *)(a + 0x258) > *(s32 *)(a + 0x250)) {
        assert_fail((const char *)str_list_box_tag_cpp, 0x1A1);
    }
    if (index < 0 || index >= *(s32 *)(a + 0x258)) {
        assert_fail((const char *)str_list_box_tag_cpp, 0x1A2);
    }
    off = index * 4 + 0xC0;
    slot = (s32 *)(a + off);
    if (*slot == 0) {
        assert_fail((const char *)str_list_box_tag_cpp, 0x1A4);
    }
    if (item == 0) {
        assert_fail((const char *)str_list_box_tag_cpp, 0x1A5);
    }
    *slot = item;
    return 1;
}
