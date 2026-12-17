/* cflags: @ee296 @eeas -O2 -G0 -Wa,-g */
#include "common.h"


typedef struct {
    u32 count;
    f32 rate;
    f32 peak;
} Rate_1EA8AC8;

void func_01EA8AC8(Rate_1EA8AC8 *r, u32 ms) {
    if (ms != 0) {
        r->rate = (f32)r->count / ((f32)ms / 1000.0f);
    } else {
        r->rate = 0;
    }
    if (r->rate > r->peak) {
        r->peak = r->rate;
    }
    r->count = 0;
}
