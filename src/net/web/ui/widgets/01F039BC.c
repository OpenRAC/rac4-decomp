/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern s32 libc_strcmp(const char *, const char *);
extern s32 xml_node_parent(s32 *arg0);
extern s32 xml_node_attribute(void *arg0, const u8 *arg1);
extern void **form_tag_module_get(void);
extern void assert_fail(char *arg0, s32 arg1);
extern s32 D_0019DF78[];
extern u8 D_0019DFA8[];

typedef struct VT {
    char pad[0x18];
    s32 (*f18)(void *, s32 *);
} VT;
typedef struct VT2 {
    char pad[0x3C];
    char *(*f3C)(void *);
} VT2;
typedef struct Obj {
    char pad[0xB0];
    VT2 *fB0;
} Obj;

/* Finds the entry in a table of 256 objects whose name matches the one looked up from node. */
Obj *func_01F039BC(s32 arg0, s32 *node, Obj **widgets) {
    VT **o;
    char *name;
    char *wanted;
    s32 i;

    if (node == 0) {
        assert_fail((char *)D_0019DF78, 0x60);
    }
    if (widgets == 0) {
        assert_fail((char *)D_0019DF78, 0x61);
    }
    o = (VT **)form_tag_module_get();
    while ((*o)->f18(o, node) == 0) {
        node = (s32 *)xml_node_parent(node);
        if (node == 0) {
            assert_fail((char *)D_0019DF78, 0x6E);
        }
    }
    wanted = (char *)xml_node_attribute(node, D_0019DFA8);
    if (wanted == 0) {
        assert_fail((char *)D_0019DF78, 0x74);
    }
    for (i = 0; i < 0x100; i++) {
        if (widgets[i] != 0) {
            name = widgets[i]->fB0->f3C(widgets[i]);
            if (name == 0) {
                assert_fail((char *)D_0019DF78, 0x7B);
            }
            if (libc_strcmp(name, wanted) == 0) {
                return widgets[i];
            }
        }
    }
    return 0;
}
