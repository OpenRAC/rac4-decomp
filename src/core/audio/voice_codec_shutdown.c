/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/core.h"

s32 voice_free_activity_detector(s32);
s32 voice_close_encoder(s32 *);
s32 voice_destroy_decoders(void *, void *, void *);

/* Shuts down the voice codec and releases what it holds; does nothing for a null pointer. */
void voice_codec_shutdown(void *codec) {
    if (codec != NULL) {
        voice_free_activity_detector(*(s32 *)codec);
        voice_destroy_decoders((u8 *)codec + 4, (u8 *)codec + 8, (u8 *)codec + 0xC);
        voice_close_encoder(codec);
    }
}
