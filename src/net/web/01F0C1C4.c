/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0xB0];
    void *fB0;
};

void func_01EF3748(void *);
extern s32 D_0016FF60[];

/* Destroys a 0xB4-byte widget and frees it when bit 0 of `flags` is set. */
void func_01F0C1C4(Type1 *widget, s32 flags) {
    s32 should_free;

    should_free = flags & 1;
    widget->fB0 = D_0016FF60;
    if (should_free != 0) {
        func_01EF3748(widget);
    }
}
