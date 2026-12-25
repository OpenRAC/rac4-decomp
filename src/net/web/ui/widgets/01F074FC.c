/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

typedef struct O O;
typedef struct { char _p0[0x18]; void (*f18)(O *, s32); } Vt;
struct O { Vt *vt; };
typedef struct { O *p; s32 x; } Slot;
/* Destroys each of the 8 objects in the table. */
void func_01F074FC(Slot *slots) {
    s32 i;
    for (i = 0; i < 8; i++) {
        if (slots[i].p != 0) {
            slots[i].p->vt->f18(slots[i].p, 1);
        }
    }
}
