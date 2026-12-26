#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    s32 mode;
    u8 *buffer;
    s32 f8;
    s32 length;
} VoiceCaptureRequest;

typedef struct {
    u8 pad0[0x225];
    u8 f225;
    u8 pad226[0x3F];
    u8 voice_enabled;
} VoiceSessionFlags;

extern void libc_memcpy(u8 *, u8 *, s32);
extern s32 voice_capture_read(s32 arg0, s32 arg1);
extern s32 voice_capture_next_block(void);
extern s32 voice_codec_encode(void *request, s32 param_a, s32 param_b, s32 param_c);

extern VoiceSessionFlags online_session_state[];
extern s32 target_frame_rate;
extern s32 voice_capture_fill_mode[];
extern u8 voice_capture_encode_buffer[];

s32 voice_local_is_talking = 0;
void *voice_codec = 0;
s32 voice_capture_encoded_size = 0;

/* Record callback of the voice stream: in mode 1 compresses captured speech until at least 0x20
   bytes are ready and copies them out, otherwise passes the buffer to `voice_capture_read`; the
   request's last word gets the length. */
void voice_stream_fill_capture(VoiceCaptureRequest *request) {
    s16 sp0;
    s32 mode;
    u8 *out;
    s32 count;
    s32 len;
    s32 pcm;
    s32 encoded;

    if (request == NULL || online_session_state[0].voice_enabled == 0) {
        return;
    }
    request->length = 0;
    mode = voice_capture_fill_mode[0];
    request->mode = mode;
    if (mode == 1) {
        out = request->buffer;
        count = (target_frame_rate == 0x1E) + 1;
        len = voice_capture_encoded_size;
        while (--count != -1 && len < 0x20) {
            sp0 = 0;
            pcm = voice_capture_next_block();
            if (pcm != 0) {
                encoded = voice_codec_encode(voice_codec, pcm, (s32)(voice_capture_encode_buffer + voice_capture_encoded_size), (s32)&sp0);
                voice_local_is_talking = sp0;
                if (sp0 != 0) {
                    voice_capture_encoded_size += encoded;
                }
            }
            len = voice_capture_encoded_size;
        }
        if (len < 0x20) {
            online_session_state[0].f225 = 1;
            return;
        }
        libc_memcpy(out, voice_capture_encode_buffer, len);
        request->length = voice_capture_encoded_size;
        online_session_state[0].f225 = 1;
        voice_capture_encoded_size = 0;
    } else {
        request->length = voice_capture_read((s32)request->buffer, request->f8);
    }
}
