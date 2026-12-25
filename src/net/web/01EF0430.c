/* cflags: @ee296 -O2 -G0 -mno-split-addresses -fno-optimize-sibling-calls  */
#include "common.h"

typedef struct {
    s32 f0;
    u8 pad4[0x10404];
    s32 f10408;
    s32 f1040C;
    s32 f10410;
    s32 f10414;
    s32 f10418;
    s32 *f1041C;
} Allocator;

extern s32 D_0016FE68[];
extern s32 func_01EF05A4(Allocator *);

/* Sets an allocator up: its method table, empty counters and a cleared block table. Returns what clearing the table gives. */
s32 func_01EF0430(Allocator *allocator) {
    allocator->f1040C = 0;
    allocator->f0 = 0;
    allocator->f10410 = 0;
    allocator->f10414 = 0;
    allocator->f10418 = 0;
    allocator->f10408 = 0;
    allocator->f1041C = D_0016FE68;
    return func_01EF05A4(allocator);
}
