/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern s32 libc_strcmp(const char *, const char *);
extern s32 xml_node_parent(s32 *arg0);
extern s32 xml_node_attribute(void *arg0, const u8 *arg1);
extern void **form_tag_module_get(void);
extern void assert_fail(char *arg0, s32 arg1);
extern char D_0019D858[];
extern u8 D_0019D8B0[];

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

/* Climbs from the node to the enclosing FORM element and returns the form in the 256-entry list
   that has its name, or 0; asserts when something is missing. */
Obj *radio_input_tag_find_form(s32 arg0, s32 *node, Obj **forms) {
    VT **o;
    char *name;
    char *form_name;
    s32 i;

    if (node == 0) {
        assert_fail(D_0019D858, 0xB0);
    }
    if (forms == 0) {
        assert_fail(D_0019D858, 0xB1);
    }
    o = (VT **)form_tag_module_get();
    while ((*o)->f18(o, node) == 0) {
        node = (s32 *)xml_node_parent(node);
        if (node == 0) {
            assert_fail(D_0019D858, 0xBE);
        }
    }
    form_name = (char *)xml_node_attribute(node, D_0019D8B0);
    if (form_name == 0) {
        assert_fail(D_0019D858, 0xC4);
    }
    for (i = 0; i < 0x100; i++) {
        if (forms[i] != 0) {
            name = forms[i]->fB0->f3C(forms[i]);
            if (name == 0) {
                assert_fail(D_0019D858, 0xCB);
            }
            if (libc_strcmp(name, form_name) == 0) {
                return forms[i];
            }
        }
    }
    return 0;
}
