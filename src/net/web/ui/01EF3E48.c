/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct Type1 Type1;
struct Type1 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
};

s32 xml_node_attribute(s32, void *);
extern s32 D_0019C880[];
extern s32 D_0019C888[];
extern s32 D_0019C890[];
extern s32 D_0019C898[];

/* Reads the four attributes naming the focus neighbors of a widget from its markup element. */
void func_01EF3E48(s32 arg0, Type1 *links, s32 element) {
    links->f0 = xml_node_attribute(element, D_0019C880);
    links->f4 = xml_node_attribute(element, D_0019C888);
    links->f8 = xml_node_attribute(element, D_0019C890);
    links->fC = xml_node_attribute(element, D_0019C898);
}
