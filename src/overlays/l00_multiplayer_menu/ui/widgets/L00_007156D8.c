/* cflags: -mno-split-addresses */
#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x50];
    s32 f50;
    f32 f54;
};

/* Stores the width and turns fitting on unless it is 0. */
void func_L00_007156D8(Type1 *row, f32 width) {
    s32 var_v0;

    var_v0 = 1;
    row->f54 = width;
    if (width == 0.0f) {
        var_v0 = 0;
    }
    row->f50 = var_v0;
}
