/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"

typedef void (*TransferBlock)(void *state, const u8 *input, u8 *output);

typedef struct {
    u8 pad00[8];
    s32 inputBlockSize;
    s32 outputBlockSize;
    u8 pad10[0x18];
    TransferBlock convert;
    u8 pad2C[4];
    s32 inputPending;
    s32 outputPending;
    void *state;
    u8 output[0x1E0];
    u8 input[0x800];
} BufferedTransfer;

extern void *libc_memcpy(void *to, const void *from, u32 count);
extern void *func_0011A41C(void *to, const void *from, u32 count);

/* Runs `inputCount` bytes through a codec into `dst`, up to `capacity` bytes, buffering leftover
   input and output; a zero block size copies. Returns the bytes written. */
s32 media_codec_process(BufferedTransfer *codec, const u8 *src, s32 inputCount, u8 *dst, s32 capacity) {
    s32 produced = 0;
    s32 count;
    if (codec->inputBlockSize == 0) {
        const s32 inputLimit = sizeof(codec->input);
        while (inputCount > 0 || capacity > 0) {
            if (capacity <= 0) {
                s32 pending = codec->inputPending;
                count = inputLimit - pending;
                if (inputCount < count)
                    count = inputCount;
                if (count > 0) {
                    libc_memcpy(codec->input + pending, src, count);
                    codec->inputPending += count;
                }
                break;
            }
            if (codec->inputPending > 0) {
                u8 *buffer = codec->input;
                count = codec->inputPending;
                if (capacity < count)
                    count = capacity;
                libc_memcpy(dst, buffer, count);
                dst += count;
                codec->inputPending -= count;
                capacity -= count;
                produced += count;
                if (codec->inputPending > 0)
                    func_0011A41C(buffer, codec->input + count, codec->inputPending);
            } else {
                if (inputCount <= 0)
                    break;
                count = capacity < inputCount ? capacity : inputCount;
                libc_memcpy(dst, src, count);
                src += count;
                dst += count;
                capacity -= count;
                inputCount -= count;
                produced += count;
            }
        }
        return produced;
    }

    if (capacity > 0x1E0)
        capacity = 0x1E0;
    while (inputCount > 0 || capacity >= codec->outputBlockSize) {
        s32 pending;
        if (inputCount > 0 && (pending = codec->inputPending) < 0x800) {
            const u8 *current = src;
            count = 0x800 - pending;
            if (inputCount < count)
                count = inputCount;
            src += count;
            libc_memcpy(codec->input + pending, current, count);
            inputCount -= count;
            codec->inputPending += count;
        } else if (capacity >= codec->outputBlockSize &&
                   capacity < codec->outputPending + codec->outputBlockSize) {
            count = codec->outputPending;
            while (capacity < count)
                count -= codec->outputBlockSize;
            libc_memcpy(dst, codec->output, count);
            dst += count;
            capacity -= count;
            codec->outputPending -= count;
            produced += count;
            if (codec->outputPending > 0)
                func_0011A41C(codec->output, codec->output + count, codec->outputPending);
        } else {
            s32 consumed = 0;
            while (codec->inputPending - consumed >= codec->inputBlockSize &&
                   codec->outputPending + codec->outputBlockSize <= 0x1E0) {
                codec->convert(codec->state, codec->input + consumed,
                                  codec->output + codec->outputPending);
                codec->outputPending += codec->outputBlockSize;
                consumed += codec->inputBlockSize;
            }
            if (consumed <= 0)
                return produced;
            codec->inputPending -= consumed;
            if (codec->inputPending > 0)
                func_0011A41C(codec->input, codec->input + consumed, codec->inputPending);
        }
    }
    return produced;
}
