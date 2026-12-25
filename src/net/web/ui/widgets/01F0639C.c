/* cflags: @ee296 -O2 -G0 -fno-gcse -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x254];
    s32 f254;
    s32 f258;
    char _p25C[0x4];
    s32 f260;
};

s32 assert_fail(void *, s32);
extern s32 D_0019E200[];

/* Returns the scroll position as a fraction of the smaller of the item and visible counts, or 0. */
f32 func_01F0639C(Type1 *list) {
    s32 n = list->f258;
    s32 m = list->f254;

    if (m < n) {
        n = m;
    }
    if (list->f260 < 0) {
        assert_fail(D_0019E200, 0x2C5);
    }
    if (list->f260 <= 0) {
        return 0.0f;
    }
    return (f32)list->f260 / (f32)n;
}
