/* cflags: -mno-split-addresses */
#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0xB6C];
    s32 fB6C;
    s32 fB70;
};

/* Sets the first shown line when it is within 0 and the line count. */
void func_L00_007159C0(Type1 *box, s32 line) {
    if ((line >= 0) && (box->fB6C >= line)) {
        box->fB70 = line;
    }
}
