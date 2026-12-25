/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x4];
    s32 f4;
};

s32 assert_fail(void *, s32);
extern s32 D_0016E65C;
extern s32 D_0019E3C8;

/* When the flag at +0x4 is set, clears it, returns the index in D_0016E65C through out and
   returns 1; otherwise 0. */
s32 func_01F07BCC(Type1 *self, s32 *out_index) {
    if (out_index == NULL) {
        assert_fail(&D_0019E3C8, 0xB1);
    }
    if (self->f4 != 0) {
        self->f4 = 0;
        *out_index = D_0016E65C;
        return 1;
    }
    return 0;
}
