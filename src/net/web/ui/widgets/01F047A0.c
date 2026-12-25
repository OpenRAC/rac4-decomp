/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct O_01F047A0 {
    u8 pad0[0xB8];
    s32 unkB8;
} O_01F047A0;

extern s32 string_compare_ignore_case(s32, char *);
extern s32 xml_node_attribute(s32, char *);
extern void func_01EEFB78(s32, s32);
extern void assert_fail(char *, s32);
extern char D_0019E090[];
extern char D_0019E0A0[];
extern char D_0019E0B0[];
extern char D_0019E0B8[];
extern char D_0019E0C8[];
extern char D_0019E0D0[];

/* Reads two required attributes of the XML node and an optional third that selects 0 or 1 for
   +0xB8. Returns 0 when one is missing or unrecognized. */
s32 func_01F047A0(O_01F047A0 *self, s32 node) {
    s32 a;
    s32 b;
    s32 v;

    a = xml_node_attribute(node, D_0019E0A0);
    b = xml_node_attribute(node, D_0019E0B0);
    if (a != 0 && b != 0) {
        func_01EEFB78(a, b);
    } else {
        assert_fail(D_0019E090, 0x6C);
        return 0;
    }
    v = xml_node_attribute(node, D_0019E0B8);
    if (v != 0) {
        if (string_compare_ignore_case(v, D_0019E0C8) == 0) {
            self->unkB8 = 0;
        } else if (string_compare_ignore_case(v, D_0019E0D0) == 0) {
            self->unkB8 = 1;
        } else {
            assert_fail(D_0019E090, 0x7F);
            return 0;
        }
    }
    return 1;
}
