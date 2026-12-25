/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"
#include "names/net.h"

typedef struct Type1 Type1;
struct Type1 {
    s32 f0;
    char _p4[0xAC];
    void *fB0;
    char _pB4[0x4];
    s32 fB8;
    s32 fBC;
};

s32 xml_node_attribute(s32, void *);
void func_01EF3318(s32, void *, void *);
void func_01EF382C();
void func_01EF6E1C(void *);
void func_01EF7140(void *, s32, void *, void *);
void func_01F06988(s32);
extern s32 D_001702C8[];
extern s32 D_0019CCB8[];
extern s32 D_0019CCC0[];
extern s32 D_0019CCD0[];

/* Constructor of a widget class: builds the base widget and reads its attributes: an icon or
   name from a fixed table, an alignment and a string. */
void func_01EF6E5C(Type1 *widget) {
    s32 text;

    func_01EF382C();
    widget->fB0 = D_001702C8;
    func_01EF6E1C(widget);
    func_01EF7140(widget, widget->f0, D_0019CCB8, (void *)((u8 *)widget + 0xB4));
    widget->fBC = 0;
    func_01EF3318(widget->f0, D_0019CCC0, (void *)((u8 *)widget + 0xBC));
    text = xml_node_attribute(widget->f0, D_0019CCD0);
    widget->fB8 = text;
    if (text != 0) {
        func_01F06988(text);
    }
}
