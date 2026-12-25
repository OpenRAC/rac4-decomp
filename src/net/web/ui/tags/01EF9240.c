/* cflags: -mno-split-addresses */
#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x10];
    s32 f10;
};

/* Returns 1 when the static image tag is selectable, else 0. */
s32 func_01EF9240(Type1 *tag) {
    s32 result;

    result = 0;
    if (tag->f10 != 0) {
        result = (s32) tag != -0xB4;
    }
    return result;
}
