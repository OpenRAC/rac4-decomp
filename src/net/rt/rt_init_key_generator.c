/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u8 rt_key_generator_ready;
s32 dme_seed_random(s32);
/* Seeds the random generator used for key words, once. */
void rt_init_key_generator(void) {
    if (rt_key_generator_ready == 0) {
        rt_key_generator_ready = 1;
        dme_seed_random(0x35D2325);
    }
}
