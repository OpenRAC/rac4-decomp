/* cflags: @ee296 -O2 -G0 -mno-split-addresses -Wa,-mips4 */
#include "common.h"
#include "names/pal/net.h"

void rt_sample_traffic_counter(void *record, u32 duration)
{
    u8 *bytes = record;

    if (duration != 0) {
        f32 counter = (f32)*(u32 *)(bytes + 0);
        f32 elapsed = (f32)duration;
        *(f32 *)(bytes + 4) = counter / (elapsed / 1000.0f);
    } else {
        *(f32 *)(bytes + 4) = 0.0f;
    }

    {
        f32 rate = *(f32 *)(bytes + 4);
        f32 maximum = *(f32 *)(bytes + 8);
        if (maximum < rate) {
            *(f32 *)(bytes + 8) = rate;
        }
    }
    *(u32 *)(bytes + 0) = 0;
}
