/* cflags: @ee296 -Os -G0 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"

typedef struct Type1 {
    u8 pad0[0x4];
    s32 f4;
} Type1;

extern void assert_fail(char *arg0, s32 arg1);
extern s32 xml_node_name(void *arg0);
extern s32 libc_strcmp(void *, const u8 *);
extern s32 func_01EF3470(s32 arg0, s32 arg1);
extern s32 xml_node_first_child(void *arg0);
extern s32 xml_node_value(void *arg0);
extern char D_0019E3C8[];
extern u8 D_0019E3E0[];
extern char D_0019E468[];
extern char D_0019E470__pal[];
extern u8 *D_0016E490[];
extern s32 D_0016E6DC;

// Asserts the node type name, walks two child keys (asserting and returning when one is missing), then compares the child's name with the two strings of D_0016E490; on a hit sets self->f4 = 1 and stores the index in D_0016E6DC.
void func_01F077F8__pal(Type1 *self, s32 node) {
    s32 child;
    s32 name;
    s32 i;
    u8 **tbl;

    if (libc_strcmp((void *)xml_node_name((void *)node), D_0019E3E0) != 0) {
        assert_fail(D_0019E3C8, 0x39);
    }
    child = func_01EF3470(node, (s32)D_0019E468);
    if (child == 0) {
        assert_fail(D_0019E3C8, 0x40);
        return;
    }
    child = func_01EF3470(child, (s32)D_0019E470__pal);
    if (child == 0) {
        assert_fail(D_0019E3C8, 0x49);
        return;
    }
    name = xml_node_value((void *)xml_node_first_child((void *)child));
    i = 0;
    tbl = D_0016E490;
    while (i < 2) {
        if (name != 0 && libc_strcmp((void *)name, *tbl) == 0) {
            self->f4 = 1;
            D_0016E6DC = i;
            break;
        }
        tbl++;
        i++;
    }
}
