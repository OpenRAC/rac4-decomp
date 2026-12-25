/* cflags: @ee29 -O2 -G0 */
/* Decompiled by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched). */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

typedef struct BufferState {
    s32 ibuf_size;
    s32 f4;
    u8 *ibuf;
    s32 ibuf_len;
    s32 ibuf_off;
} BufferState;

typedef struct BufferedBio {
    u8 pad0[0x20];
    BufferState *state;
    s32 next_bio;
} BufferedBio;

extern u8 *libc_memcpy(u8 *, u8 *, s32);
extern void bio_reset_retry_flags(BufferedBio *arg0);
extern s32 func_L00_00516990(s32, u8 *, s32);
extern void bio_copy_next_retry(BufferedBio *);

/* Reads up to size bytes through the input buffer, refilling it from the next object in the
   chain or reading directly for large requests. Returns the count, or the error or end value if
   nothing was read. */
s32 buffer_read(BufferedBio *bio, u8 *out, s32 size) {
    BufferState *state;
    s32 total = 0;
    s32 count;

    if (out == NULL) {
        return 0;
    }
    state = bio->state;
    if (state == NULL) {
        return 0;
    }
    if (bio->next_bio == 0) {
        return 0;
    }
    bio_reset_retry_flags(bio);
loop:
    {
        count = state->ibuf_len;
        if (count != 0) {
            if (size < count) {
                count = size;
            }
            total += count;
            libc_memcpy(out, state->ibuf + state->ibuf_off, count);
            state->ibuf_off += count;
            state->ibuf_len -= count;
            if (size == count) {
                return total;
            }
            size -= count;
            out += count;
        }
        if (state->ibuf_size < size) {
            for (;;) {
                count = func_L00_00516990(bio->next_bio, out, size);
                if (count <= 0) {
                    bio_copy_next_retry(bio);
                    if (count < 0) {
                        return total > 0 ? total : count;
                    }
                    if (count == 0) {
                        return total;
                    }
                }
                total += count;
                if (size == count) {
                    return total;
                }
                out += count;
                size -= count;
            }
        }
        count = func_L00_00516990(bio->next_bio, state->ibuf, state->ibuf_size);
        if (count <= 0) {
            bio_copy_next_retry(bio);
            if (count < 0) {
                return total > 0 ? total : count;
            }
            if (count == 0) {
                return total;
            }
        }
        state->ibuf_len = count;
        state->ibuf_off = 0;
        goto loop;
    }
}
