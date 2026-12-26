/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void libc_memset(void *, s32, s32);
extern s32 libc_strcmp(const char *, const char *);
extern s32 xml_node_next(s32 *arg0);
extern s32 xml_node_first_child(void *arg0);
extern s32 xml_node_attribute(void *arg0, const u8 *arg1);
extern s32 xml_node_name(void *arg0);
extern s32 web_get_heap(void);
extern s32 heap_alloc(s32, s32, s32, s32, s32);
extern s32 ui_read_bool_attribute(s32 arg0, s32 arg1, s32 *arg2);
extern u8 str_option[];
extern u8 str_select_tag_cpp[];
extern u8 str_value[];
extern u8 str_selected[];

/* Collects the item children of the list's markup element into two arrays (element and value)
   and notes which one is marked as selected. Returns whether any item was stored. */
s32 select_tag_load_items(u8 *widget) {
    s32 child;
    s32 count;
    s32 s0;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_a0;
    s32 sp0;

    count = 0;
    child = xml_node_first_child(*(void **)widget);
    if (child != 0) {
        do {
            temp_v0 = xml_node_name((void *)child);
            if (temp_v0 != 0) {
                if (libc_strcmp((const char *)temp_v0, (const char *)str_option) == 0) {
                    count += 1;
                }
            }
            child = xml_node_next((s32 *)child);
        } while (child != 0);
    }
    *(s32 *)(widget + 0xC4) = count;
    if (count <= 0) {
        return 0;
    }
    *(s32 *)(widget + 0xCC) = heap_alloc(web_get_heap(), *(s32 *)(widget + 0xC4) * 4, 0, 0x10F, (s32)str_select_tag_cpp);
    temp_v0_2 = heap_alloc(web_get_heap(), *(s32 *)(widget + 0xC4) * 4, 0, 0x110, (s32)str_select_tag_cpp);
    temp_a0 = *(s32 *)(widget + 0xCC);
    *(s32 *)(widget + 0xD0) = temp_v0_2;
    if (temp_a0 == 0 || temp_v0_2 == 0) {
        return 0;
    }
    count = 0;
    libc_memset((void *)temp_a0, 0, *(s32 *)(widget + 0xC4) * 4);
    libc_memset((void *)*(s32 *)(widget + 0xD0), 0, *(s32 *)(widget + 0xC4) * 4);
    child = xml_node_first_child(*(void **)widget);
    while (child != 0) {
        temp_v0 = xml_node_name((void *)child);
        if (temp_v0 != 0) {
            if (libc_strcmp((const char *)temp_v0, (const char *)str_option) == 0) {
                s0 = count * 4;
                *(s32 *)(s0 + *(s32 *)(widget + 0xCC)) = child;
                temp_v0 = xml_node_attribute((void *)child, str_value);
                s0 = s0 + *(s32 *)(widget + 0xD0);
                *(s32 *)s0 = temp_v0;
                sp0 = 0;
                ui_read_bool_attribute(child, (s32)str_selected, &sp0);
                if (sp0 != 0) {
                    *(s32 *)(widget + 0xC8) = count;
                }
                count += 1;
            }
        }
        child = xml_node_next((s32 *)child);
    }
    return count > 0;
}
