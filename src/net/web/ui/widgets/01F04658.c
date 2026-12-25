/* cflags: @ee296 -O2 -G0 -fno-optimize-sibling-calls -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0xB0];
    void *fB0;
    s32 fB4;
};

void func_01EF382C(void *);
void func_01F045E8(Type1 *);
s32 func_01F0471C(Type1 *, s32);
s32 func_01F047A0(Type1 *, s32);
s32 func_01F048C4(Type1 *, s32, void *, s32 *);
void assert_fail(char *, s32);
extern void *D_00170C48[];
extern s32 D_0019E080[];
extern s32 D_0019E090[];

/* Constructs a widget from an XML node: reads its option attribute and parses the matching
   settings (0 and 1 one way, 2 another), asserting on anything else. */
void func_01F04658(Type1 *self, s32 flag) {
    func_01EF382C(self);
    self->fB0 = D_00170C48;
    func_01F045E8(self);
    func_01F048C4(self, flag, D_0019E080, &self->fB4);
    switch (self->fB4) {
    case 0:
    case 1:
        func_01F0471C(self, flag);
        break;
    case 2:
        func_01F047A0(self, flag);
        break;
    default:
        assert_fail((char *)D_0019E090, 0x32);
        break;
    }
}
