/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

/* checks the two links of the object at self, runs its hooks for the flags at 0x98 and 0x9C, then returns 1 */
extern u32 func_01EED8A4(s32, s32, s32);
extern void assert_fail(const char *, s32);
extern char D_0019DFE8[];

typedef struct Type1 Type1;
typedef struct { char _p0[0x68]; void (*f68)(Type1 *, s32); void (*f6C)(Type1 *, s8); } Type2;
struct Type1 { s32 f0; char _p4[0x7C]; s32 *f80; char _p84[0x14]; s32 f98; s32 f9C; char _pA0[0x10]; Type2 *vt; };

/* Runs the widget's hooks at +0x68 and +0x6C for the input events enabled by the flags at +0x98
   and +0x9C. Returns 1. */
s32 func_01F03D08(Type1 *self, s32 arg1) {
    s32 input;
    u32 var_a1;

    input = self->f80[1];
    if (self->f0 == 0) {
        assert_fail(D_0019DFE8, 0xA);
    }
    if (input == 0) {
        assert_fail(D_0019DFE8, 0xB);
    }
    if (arg1 == 0) {
        assert_fail(D_0019DFE8, 0xC);
    }
    if (self->f98 != 0) {
        self->vt->f68(self, input);
    }
    if ((self->f9C != 0) && (((var_a1 = func_01EED8A4(input, 0x11, 4)) != 0) || ((var_a1 = func_01EED8A4(input, 0x11, 5)) != 0))) {
        self->vt->f6C(self, var_a1);
    }
    return 1;
}
