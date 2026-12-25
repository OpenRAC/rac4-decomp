/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

typedef struct { char _p0[8]; s32 f8[26]; s32 f70[26]; void *fD8; } WebInput;
extern char D_0016FE18[];
/* Constructs an input mapping: clears its two tables of 26 button codes. */
void func_01EED5EC(WebInput *input) {
    u32 i;
    input->fD8 = D_0016FE18;
    for (i = 0; i < 26; i++) {
        input->f70[i] = 0;
        input->f8[i] = 0;
    }
}
