/* cflags: @ee296 -O2 -G0 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"
#include "names/net.h"

typedef struct Type1 {
    s32 f0;
    u8 pad4[0xC];
    s32 f10;
    u8 pad14[0x9C];
    s32 *fB0;
    s32 fB4;
} Type1;

s32 xml_node_attribute(s32, s32 *);
void func_01EF382C(void);
void func_01F03E04(Type1 *);
void func_01F06988(s32);
extern s32 D_00170BB8[];
extern s32 D_0019E010[];

/* Constructs a widget: sets its virtual table and reads an XML attribute into +0xB4,
   URL-decoding it and marking +0x10 when present. */
void func_01F03E40(Type1 *self)
{
    func_01EF382C();
    self->fB0 = D_00170BB8;
    func_01F03E04(self);
    self->fB4 = xml_node_attribute(self->f0, D_0019E010);
    if (self->fB4 != 0) {
        self->f10 = 1;
        func_01F06988(self->fB4);
    } else {
        self->f10 = 0;
    }
}
