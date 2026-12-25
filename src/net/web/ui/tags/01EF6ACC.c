/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

typedef struct Type1 Type1;
typedef struct { char _p0[8]; void (*f8)(Type1 *, s32); } Type2;
struct Type1 { Type2 *vt; };
extern Type1 *D_0016E574;
/* Destroys this widget type's factory object, if it was created, and clears the pointer. */
void func_01EF6ACC(void) {
    if (D_0016E574 != NULL) {
        D_0016E574->vt->f8(D_0016E574, 3);
        D_0016E574 = NULL;
    }
}
