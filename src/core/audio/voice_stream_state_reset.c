/* cflags: -G0 */
#include "common.h"
#include "names/core.h"

typedef struct {
    s32 f0, f4, f8, fC, f10, f14, f18, f1C, f20, f24;
} VoiceStreamState;

/* Resets a voice stream state record (field at +8 to 1, the others to 0). Returns 1 for a null
   pointer, else 0. */
s32 voice_stream_state_reset(VoiceStreamState *stream) {
    if (stream == 0) {
        return 1;
    }
    stream->f8 = 1;
    stream->f0 = 0;
    stream->f4 = 0;
    stream->fC = 0;
    stream->f10 = 0;
    stream->f14 = 0;
    stream->f1C = 0;
    stream->f20 = 0;
    stream->f24 = 0;
    stream->f18 = 0;
    return 0;
}
