/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x4];
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    char _p1C[0x4];
    s32 f20;
};

s32 func_01EF0550(s32, s32);

/* Resets the download buffer: status 500, data freed, sizes and done flag cleared. */
void func_01F0C4EC(Type1 *sink) {
    s32 data;

    sink->f4 = 0x1F4;
    data = sink->f8;
    if (data != 0) {
        func_01EF0550(sink->f18, data);
        sink->f8 = 0;
    }
    sink->fC = 0;
    sink->f10 = 0;
    sink->f14 = 0;
    sink->f20 = 0;
}
