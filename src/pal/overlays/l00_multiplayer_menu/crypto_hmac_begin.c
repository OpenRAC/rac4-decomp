/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/levels.h"

typedef struct BufferState BufferState;
typedef struct BufferConfig BufferConfig;

extern s32 evp_digest_init(BufferState *state, BufferConfig *config);

typedef struct {
    BufferConfig *config;
    BufferState *state;
} CallbackBuffer;

typedef struct {
    u8 pad00[0x14];
    s32 mode;
    u8 pad18[4];
    CallbackBuffer *buffer;
} BufferCallback;

typedef struct {
    u32 count;
    void *data;
} BufferRequest;

extern s32 func_L00_0051B060(void *buffer, void *data, s32 count, s32 configAddress);

s32 crypto_hmac_begin(BufferCallback *callback, const BufferRequest *request)
{
    CallbackBuffer *buffer;
    s32 result = 0;

    if (evp_digest_init(callback->buffer->state, callback->buffer->config) == 0) {
        result = 0x2711;
    } else if (callback->mode == 3) {
        void *data = NULL;
        u32 count = 0;
        if (request != NULL) {
            count = request->count;
            if (count >= 0x41) {
                result = 0x2726;
                goto done;
            }
            data = request->data;
        }
        buffer = callback->buffer;
        if (func_L00_0051B060(buffer, data, (s32)count, (s32)buffer->config) == 0) {
            result = 0x2711;
        }
    }
done:
    return result;
}
