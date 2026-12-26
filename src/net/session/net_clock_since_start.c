#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

s32 net_clock_start(void);
s32 net_clock_since(s32 a0, void * a1);

extern u8 net_clock_started[];
extern s32 net_clock_origin[];
#define D_00168BA0 (D_00168BA0_[0])
#define D_1B23E0 (D_1B23E0_[0])

/* Stores in a0 the time elapsed since the clock origin, starting the clock first if needed.
   Returns 0, 2 for NULL, or an error. */
s32 net_clock_since_start(void *out) {
    s32 error;

    error = 2;
    if (out != NULL) {
        if (net_clock_started_full == 0) {
            error = net_clock_start();
            if (error == 0) {
                goto block_4;
            }
        } else {
block_4:
            error = net_clock_since((s32) &net_clock_origin_short, out);
        }
    }
    return error;
}
