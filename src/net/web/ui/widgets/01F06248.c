/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -fno-gcse -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x250];
    s32 f250;
    s32 f254;
    s32 f258;
    char _p25C[0x4];
    s32 f260;
};

void assert_fail(void *, s32);
extern s32 D_0019E200[];

/* Returns the index of the first visible item, after asserting that it is in range. */
s32 func_01F06248(Type1 *list) {
    s32 temp_a1;
    s32 temp_v0;
    s32 temp_v1;

    if (list->f250 >= 0x65) {
        assert_fail(D_0019E200, 0x29A);
    }
    if (list->f258 > list->f250) {
        assert_fail(D_0019E200, 0x29B);
    }
    temp_v1 = list->f258;
    temp_v0 = list->f254;
    temp_a1 = list->f260;
    if (temp_v0 < temp_v1) {
        if ((temp_v1 - temp_v0) < temp_a1) {
            assert_fail(D_0019E200, 0x29E);
        }
    } else if (temp_a1 >= temp_v1) {
        assert_fail(D_0019E200, 0x2A2);
    }
    return list->f260;
}
