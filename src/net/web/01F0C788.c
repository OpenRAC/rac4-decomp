/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x8];
    s32 f8;
    char _pC[0x4];
    s32 f10;
    s32 f14;
    char _p18[0x8];
    s32 f20;
};

s32 func_01F06FB4(s32, s32, s32);

/* Marks the download done, first processing the data when its kind is 1, 2 or 3. */
void func_01F0C788(Type1 *sink) {
    s32 kind;

    kind = sink->f10;
    if ((u32) (kind - 1) < 3U) {
        func_01F06FB4(sink->f8, sink->f14, kind);
    }
    sink->f20 = 1;
}
