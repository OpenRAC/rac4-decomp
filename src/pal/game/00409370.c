/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    char _p0[8];
    s32 f8;
} State;

s32 func_00409370__pal(State *state)
{
    if (state->f8 != 0) {
        return 6;
    }
    state->f8 = 0;
    return 0;
}
