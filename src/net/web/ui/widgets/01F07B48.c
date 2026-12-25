/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"
#include "names/net.h"

extern s32 xml_node_attribute(void *arg0, const u8 *arg1);
extern void func_01F077F8(void *a0, void *a1, void *a2, void *a3);
extern void func_01F0792C(void *a0, s32 arg1, void *arg2, s32 arg3, void *arg4);
extern u8 D_0019E440[];

/* Dispatches to one of two handlers depending on a lookup result. */
void func_01F07B48(void *arg0, void *node, s32 arg2, void *arg3, void *arg4) {
    s32 v;

    v = xml_node_attribute(node, D_0019E440);
    if (v != 0) {
        func_01F0792C(arg0, (s32)node, arg3, v, arg4);
    } else {
        func_01F077F8(arg0, node, arg3, arg4);
    }
}
