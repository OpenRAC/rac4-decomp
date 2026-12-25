/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x66E4];
    s32 f66E4;
};

s32 assert_fail(void *, s32);
extern s32 D_0019D9E8[];

/* Stores a pointer in the form at +0x66E4; asserts if it is null or one is already stored. */
void func_01EFEED0(Type1 *form, s32 arg1) {
    if (arg1 == 0) {
        assert_fail(D_0019D9E8, 0x125);
    }
    if (form->f66E4 != 0) {
        assert_fail(D_0019D9E8, 0x12C);
        return;
    }
    form->f66E4 = arg1;
}
