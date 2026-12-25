/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -fno-gcse -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x250];
    s32 f250;
    char _p254[0x4];
    s32 f258;
};

void assert_fail(void *, s32);
extern s32 D_0019E200;

/* Returns the number of items, after asserting the list's bounds. */
s32 func_01F056C8(Type1 *list) {
    if (list->f250 >= 0x65) {
        assert_fail(&D_0019E200, 0x163);
    }
    if (list->f258 > list->f250) {
        assert_fail(&D_0019E200, 0x164);
    }
    if (list->f258 < 0) {
        assert_fail(&D_0019E200, 0x165);
    }
    return list->f258;
}
