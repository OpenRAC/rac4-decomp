/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { s32 f0, f4, f8, fC; } ClockState;
extern ClockState D_001B23E8;
extern s32 func_01EABAF8(void);

/* Read the clock words after the update succeeds. */
s32 func_01EAB6A8__pal(s32 *output)
{
    s32 status;
    const ClockState *clock;

    if (output == NULL) {
        return 2;
    }
    {
        status = func_01EABAF8();
        clock = &D_001B23E8;
        if (status != 0) {
            return 0x640;
        }
        output[0] = clock->f0;
        output[1] = clock->f8;
    }
    return 0;
}
