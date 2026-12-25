/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/resident_data.h"

typedef struct { s32 f0, f4, f8, fC; } G;
extern u8 net_clock_state_ready;
extern G D_001B23E8;
s32 func_01EABAE8(void);
/* On the first call clears the three words at D_001B23E8 and stores the result of func_01EABAE8
   in the fourth. Returns 0. */
s32 func_01EABA88(void) {
    if (net_clock_state_ready == 0) {
        D_001B23E8.f0 = 0;
        D_001B23E8.f4 = 0;
        D_001B23E8.f8 = 0;
        D_001B23E8.fC = func_01EABAE8();
        net_clock_state_ready = 1;
    }
    return 0;
}
