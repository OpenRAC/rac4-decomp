/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern char str_text_area_tag_cpp[];
extern u8 str_name_3[];
extern s32 libc_strcmp(const char *, const char *);
extern void *xml_node_parent(void *);
extern void *xml_node_attribute(void *, const u8 *);
extern void **form_tag_module_get(void);
extern void assert_fail(char *, s32);

/* Climbs from the node to the enclosing FORM element and returns the form in the 256-entry list
   that has its name, or 0. */
void *text_area_tag_find_form(void *arg0, void *node, void **forms) {
    void **var_s1;
    void *cur;
    void *form_name;
    void *r;
    void *fn;
    s32 i;

    if (node == 0) {
        assert_fail(str_text_area_tag_cpp, 0x3A8);
    }
    if (forms == 0) {
        assert_fail(str_text_area_tag_cpp, 0x3A9);
    }
    var_s1 = form_tag_module_get();
    goto check;
advance:
    node = xml_node_parent(node);
    if (node == 0) {
        return node;
    }
check:
    fn = *(void **)((u8 *)*var_s1 + 0x18);
    if (((s32 (*)(void **, void *))fn)(var_s1, node) == 0) {
        goto advance;
    }
    form_name = xml_node_attribute(node, str_name_3);
    if (form_name == 0) {
        assert_fail(str_text_area_tag_cpp, 0x3BB);
    }
    var_s1 = forms;
    i = 0;
loop10:
    cur = var_s1[0];
    if (cur != 0) {
        fn = *(void **)((u8 *)cur + 0xB0);
        fn = *(void **)((u8 *)fn + 0x3C);
        r = (void *)((s32 (*)(void *))fn)(cur);
        if (r == 0) {
            assert_fail(str_text_area_tag_cpp, 0x3C2);
        }
        if (libc_strcmp((const char *)r, (const char *)form_name) == 0) {
            return var_s1[0];
        }
        i++;
    } else {
        i++;
    }
    var_s1++;
    if (i >= 0x100) {
        return 0;
    }
    goto loop10;
}
