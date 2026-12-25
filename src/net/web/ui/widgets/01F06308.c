/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -fno-gcse -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x250];
    s32 f250;
    s32 f254;
    s32 f258;
};

s32 assert_fail(void *, s32);
extern s32 D_0019E200[];

/* Returns the number of visible rows, after asserting the list's bounds. */
s32 func_01F06308(Type1 *list) {
    if (list->f250 >= 0x65) {
        assert_fail(D_0019E200, 0x2AA);
    }
    if (list->f258 > list->f250) {
        assert_fail(D_0019E200, 0x2AB);
    }
    if (list->f254 > list->f250) {
        assert_fail(D_0019E200, 0x2AC);
    }
    return list->f254;
}
