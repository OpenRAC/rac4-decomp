/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

typedef struct Type1 Type1;
typedef struct { char _p0[8]; void (*f8)(Type1 *, s32); } Type2;
struct Type1 { Type2 *vt; };
extern Type1 *D_0016E5D4;
/* Destroys the single object held in D_0016E5D4, if any, and clears the pointer. */
void func_01F00490(void) {
    if (D_0016E5D4 != NULL) {
        D_0016E5D4->vt->f8(D_0016E5D4, 3);
        D_0016E5D4 = NULL;
    }
}
