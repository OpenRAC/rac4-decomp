/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

typedef struct Type1 Type1;
typedef struct { char _p0[8]; void (*f8)(Type1 *, s32); } Type2;
struct Type1 { Type2 *vt; };
extern Type1 *D_0016F6B0;
/* Destroys the factory of the 0xB4-byte widget if it exists. */
void func_01F0C3D4(void) {
    if (D_0016F6B0 != NULL) {
        D_0016F6B0->vt->f8(D_0016F6B0, 3);
        D_0016F6B0 = NULL;
    }
}
