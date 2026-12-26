/* cflags: @ee296 @eeas -O2 -G0 -Wa,-g */
#include "common.h"
#include "names/net.h"


typedef struct {
    u32 count;
    f32 rate;
    f32 peak;
} TrafficCounter;

/* Turns the counter total into a rate per second over the elapsed milliseconds, keeps the peak
   and clears the total. */
void rt_sample_traffic_counter(TrafficCounter *counter, u32 elapsed_ms) {
    if (elapsed_ms != 0) {
        counter->rate = (f32)counter->count / ((f32)elapsed_ms / 1000.0f);
    } else {
        counter->rate = 0;
    }
    if (counter->rate > counter->peak) {
        counter->peak = counter->rate;
    }
    counter->count = 0;
}
