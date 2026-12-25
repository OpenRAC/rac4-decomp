/* cflags: @ee296 -O2 -G0 -fno-gcse -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x250];
    s32 f250;
    s32 f254;
    s32 f258;
    s32 f25C;
    s32 f260;
};

s32 assert_fail(void *, s32);
extern s32 D_0019E200[];

/* Adjusts the scroll position so that the selected item is visible; sets the selection to -1
   when there are none. */
void func_01F0574C(Type1 *list) {
    if (list->f250 >= 0x65) {
        assert_fail(D_0019E200, 0x16D);
    }
    if (list->f258 > list->f250) {
        assert_fail(D_0019E200, 0x16E);
    }
    if (list->f25C < list->f260) {
        assert_fail(D_0019E200, 0x16F);
    }
    if (list->f25C >= (list->f260 + list->f254)) {
        assert_fail(D_0019E200, 0x170);
    }
    list->f25C = -1;
}
