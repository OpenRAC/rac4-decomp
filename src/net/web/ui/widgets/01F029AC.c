/* cflags: @ee296 -O2 -G0 -mno-split-addresses -falign-jumps=1 */
#include "common.h"
#include "names/net.h"

typedef struct {
    u8 pad0[0x7C];
    s32 f7C;
} A0T;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
} A2T;

extern s32 xml_node_first_child(void *arg0);
extern s32 xml_node_attribute(void *arg0, const u8 *arg1);
extern s32 xml_node_value(void *arg0);
extern s32 xml_node_has_children(void *arg0);
extern void func_01EF3318(void *arg0, const u8 *arg1, void *arg2);
extern void func_01F06988(s8 *arg0);
extern void assert_fail(char *arg0, s32 arg1);
extern u32 D_0016E3A8;
extern u8 D_0019DC20[];
extern u8 D_0019DC98[];
extern u8 D_0019DCB0[];
extern u8 D_0019DEC0[];
extern u8 D_0019DEC8[];

/* Fills a cell from an XML node: a running id, attribute strings and the text of its child.
   Returns 0 for a null argument, else 1. */
s32 func_01F029AC(A0T *arg0, s32 node, A2T *cell) {
    u32 id;
    if (node == 0 || cell == 0) {
        assert_fail((char *)D_0019DC20, 0x549);
        return 0;
    }
    id = D_0016E3A8++;
    cell->f14 = id;
    cell->fC = xml_node_attribute((void *)node, D_0019DC98);
    if (xml_node_has_children((void *)node) == 0) {
        return 1;
    }
    if (xml_node_has_children((void *)node) != 0) {
        cell->f0 = xml_node_value((void *)xml_node_first_child((void *)node));
    } else {
        cell->f0 = 0;
    }
    cell->f4 = xml_node_attribute((void *)node, D_0019DEC0);
    if (arg0->f7C != 0) {
        cell->f8 = xml_node_attribute((void *)node, D_0019DCB0);
    }
    if (cell->f4 != 0) {
        func_01F06988((s8 *)cell->f4);
    }
    cell->fC = xml_node_attribute((void *)node, D_0019DC98);
    cell->f10 = 0;
    func_01EF3318((void *)node, D_0019DEC8, &cell->f10);
    return 1;
}
