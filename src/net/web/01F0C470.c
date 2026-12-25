/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"

s32 func_01F0C4CC(void **);
s32 func_01F0C4EC();
extern s32 D_00171170[];

/* Destroys a download memory buffer and frees the object when bit 0 of `flags` is set. */
void func_01F0C470(void **sink, s32 flags) {
    *sink = D_00171170;
    func_01F0C4EC();
    if (flags & 1) {
        func_01F0C4CC(sink);
    }
}
