/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern void func_004FAD28(void *);
extern void *crypto_malloc();

/* Allocates a buffering filter's state and its two 0x400-byte buffers and attaches them to the
   object. Returns 1, or 0 on failure. */
s32 bio_buffer_new(void *bio) {
    void *state;
    void *buffer;

    state = crypto_malloc(0x20);
    if (state == 0) {
        return 0;
    }
    buffer = crypto_malloc(0x400);
    *(void **)((u8 *)state + 0x8) = buffer;
    if (buffer == 0) {
        goto fail;
    }
    buffer = crypto_malloc(0x400);
    *(void **)((u8 *)state + 0x14) = buffer;
    if (buffer == 0) {
        func_004FAD28(*(void **)((u8 *)state + 0x8));
fail:
        func_004FAD28(state);
        return 0;
    }
    *(s32 *)((u8 *)state + 0xC) = 0;
    *(s32 *)((u8 *)state + 0x0) = 0x400;
    *(s32 *)((u8 *)state + 0x4) = 0x400;
    *(s32 *)((u8 *)state + 0x10) = 0;
    *(s32 *)((u8 *)state + 0x18) = 0;
    *(s32 *)((u8 *)state + 0x1C) = 0;
    *(s32 *)((u8 *)bio + 0xC) = 1;
    *(void **)((u8 *)bio + 0x20) = state;
    *(s32 *)((u8 *)bio + 0x14) = 0;
    return 1;
}
