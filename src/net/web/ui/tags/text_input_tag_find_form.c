/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 libc_strcmp(const char *, const char *);
extern s32 xml_node_attribute(void *arg0, const u8 *arg1);
extern void **form_tag_module_get(void);
extern void assert_fail(char *arg0, s32 arg1);
extern char str_text_input_tag_cpp[];
extern u8 str_name_4[];

/* Returns the form in the 256-entry list that has the name of the FORM element enclosing the
   node, or 0. */
void *text_input_tag_find_form(s32 arg0, void *node, void **forms) {
    void **tbl;
    void **list;
    void **p;
    void *ent;
    void *fn;
    void *r;
    s32 form_name;
    s32 name;
    s32 i;

    if (node == 0) {
        assert_fail(str_text_input_tag_cpp, 0x311);
    }
    if (forms == 0) {
        assert_fail(str_text_input_tag_cpp, 0x312);
    }
    tbl = form_tag_module_get();
    r = ((void *(*)(void **, void *))((s32 *)*tbl)[6])(tbl, node);
    if (r == 0) {
        return r;
    }
    form_name = xml_node_attribute(node, str_name_4);
    if (form_name == 0) {
        assert_fail(str_text_input_tag_cpp, 0x31F);
    }
    i = 0;
    list = forms;
    p = forms;
    do {
        ent = *p;
        p++;
        if (ent != 0) {
            fn = *(void **)((u8 *)ent + 0xB0);
            fn = *(void **)((u8 *)fn + 0x3C);
            name = ((s32 (*)(void *))fn)(ent);
            if (name == 0) {
                assert_fail(str_text_input_tag_cpp, 0x326);
            }
            if (libc_strcmp((const char *)name, (const char *)form_name) == 0) {
                return *list;
            }
        }
        i++;
        list++;
    } while (i < 0x100);
    return 0;
}
