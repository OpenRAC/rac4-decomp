/* cflags: @ee296 -O2 -G0 -fno-gcse -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x250];
    s32 f250;
    char _p254[0x4];
    s32 f258;
    s32 f25C;
};

void assert_fail(void *, s32);
extern s32 D_0019E200;

/* Returns the selected item index, after asserting the list's bounds. */
s32 func_01F060F4(Type1 *list) {
    s32 temp_v1;

    if (list->f250 >= 0x65) {
        assert_fail(&D_0019E200, 0x287);
    }
    if (list->f258 > list->f250) {
        assert_fail(&D_0019E200, 0x288);
    }
    temp_v1 = list->f258;
    if ((list->f25C >= temp_v1) && (temp_v1 != 0)) {
        assert_fail(&D_0019E200, 0x289);
    }
    return list->f25C;
}
