/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct Type1 Type1;
struct Type1 {
    s32 f0;
    char _p4[0xAC];
    void *fB0;
    char _pB4[0x104];
    s32 f1B8;
};

s32 xml_node_parent(s32);
s32 xml_node_attribute(s32, void *);
s32 func_01EF30EC(s32, void *, void *);
void func_01EF382C(void *, s32, s32);
void func_01F0381C(void *);
void func_01F03950(void *, s32);
void func_01F03B10(void *, s32, s32);
void assert_fail(void *, s32);
extern s32 D_00170B28[];
extern s32 D_0019DF70[];
extern s32 D_0019DF78[];
extern s32 D_0019DF90[];

/* Constructs a widget from its XML node: reads two attributes, one of them into +0x1B8 (0 when
   absent), and looks up its registry. */
void func_01F03864(Type1 *self, s32 arg1, s32 arg2, s32 arg3) {
    s32 temp_v0;

    func_01EF382C(self, arg1, arg3);
    self->fB0 = D_00170B28;
    func_01F0381C(self);
    temp_v0 = xml_node_attribute(self->f0, D_0019DF70);
    if (temp_v0 != 0) {
        func_01F03950(self, temp_v0);
    } else {
        assert_fail(D_0019DF78, 0x2F);
    }
    if (func_01EF30EC(self->f0, D_0019DF90, (void *)((u8 *)self + 0x1B8)) == 0) {
        self->f1B8 = 0;
    }
    func_01F03B10(self, xml_node_parent(self->f0), arg2);
}
