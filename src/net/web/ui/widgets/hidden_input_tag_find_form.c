/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 libc_strcmp(const char *, const char *);
extern s32 xml_node_parent(s32 *arg0);
extern s32 xml_node_attribute(void *arg0, const u8 *arg1);
extern void **form_tag_module_get(void);
extern void assert_fail(char *arg0, s32 arg1);
extern s32 str_hidden_input_tag_cpp[];
extern u8 str_name_8[];

typedef struct FormTagFactoryVtable {
    char pad[0x18];
    s32 (*is_form_node)(void *, s32 *);
} FormTagFactoryVtable;
typedef struct FormTagVtable {
    char pad[0x3C];
    char *(*get_name)(void *);
} FormTagVtable;
typedef struct FormTag {
    char pad[0xB0];
    FormTagVtable *vtable;
} FormTag;

/* Finds the entry in a table of 256 objects whose name matches the one looked up from node. */
FormTag *hidden_input_tag_find_form(s32 arg0, s32 *node, FormTag **widgets) {
    FormTagFactoryVtable **o;
    char *name;
    char *wanted;
    s32 i;

    if (node == 0) {
        assert_fail((char *)str_hidden_input_tag_cpp, 0x60);
    }
    if (widgets == 0) {
        assert_fail((char *)str_hidden_input_tag_cpp, 0x61);
    }
    o = (FormTagFactoryVtable **)form_tag_module_get();
    while ((*o)->is_form_node(o, node) == 0) {
        node = (s32 *)xml_node_parent(node);
        if (node == 0) {
            assert_fail((char *)str_hidden_input_tag_cpp, 0x6E);
        }
    }
    wanted = (char *)xml_node_attribute(node, str_name_8);
    if (wanted == 0) {
        assert_fail((char *)str_hidden_input_tag_cpp, 0x74);
    }
    for (i = 0; i < 0x100; i++) {
        if (widgets[i] != 0) {
            name = widgets[i]->vtable->get_name(widgets[i]);
            if (name == 0) {
                assert_fail((char *)str_hidden_input_tag_cpp, 0x7B);
            }
            if (libc_strcmp(name, wanted) == 0) {
                return widgets[i];
            }
        }
    }
    return 0;
}
