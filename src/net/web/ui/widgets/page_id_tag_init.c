/* cflags: @ee296 -Os -G0 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 libc_strcmp(void *, const u8 *);
extern s32 xml_node_attribute(void *arg0, const u8 *arg1);
extern char *web_copy_string(char *dst, char *src, u32 size);
extern s32 web_get_manager(void);
extern void ui_widget_init(void *);
extern s32 ui_widget_get_name(s32 arg0);
extern void assert_fail(char *arg0, s32 arg1);

extern u8 page_id_tag_vtable[];
extern char str_page_idtag_2[];
extern char str_page_idtag_cpp[];
extern u8 str_name_12[];

/* Initialize a network handler object, assert no duplicate name exists in the active list, and bind its sub-handle. */
void page_id_tag_init(void *arg0, void *arg1) {
    s32 i;
    void **list;

    ui_widget_init(arg0);
    *(void **)((u8 *)arg0 + 0xB0) = page_id_tag_vtable;
    web_copy_string((char *)arg0 + 0x38, str_page_idtag_2, 0x40);

    list = (void **)(*(u32 *)(*(u8 **)(web_get_manager() + 0xA4) + 0x635C) + 8);
    for (i = 0; i < 0x100 && list[i] != 0; i++) {
        if (list[i] != arg0) {
            if (libc_strcmp((void *)ui_widget_get_name((s32)list[i]), (const u8 *)str_page_idtag_2) == 0) {
                assert_fail(str_page_idtag_cpp, 0x24);
            }
        }
    }

    *(s32 *)((u8 *)arg0 + 0x34) = xml_node_attribute(arg1, str_name_12);
    if (*(s32 *)((u8 *)arg0 + 0x34) == 0) {
        assert_fail(str_page_idtag_cpp, 0x2A);
    }
}
