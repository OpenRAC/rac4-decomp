/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/core.h"

u16 voice_set_hold(void * a0, u16 a1);
u16 voice_set_sensitivity(void * a0, u16 a1);

/* Applies two fixed settings (0x113 and 0xA0) to the codec handle. */
void voice_codec_set_activity_levels(void *handle) {
    voice_set_hold(handle, 0x113U);
    voice_set_sensitivity(handle, 0xA0U);
}
