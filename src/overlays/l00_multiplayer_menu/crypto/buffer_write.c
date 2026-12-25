/* cflags: @ee29 -O2 -G0 */
#include "menu_buffered_io.h"
#include "names/core.h"
#include "names/levels.h"

extern void libc_memcpy(u8 *, u8 *, s32);
extern void bio_reset_retry_flags(void *arg0);
extern s32 bio_write(void *o, void *a1, s32 a2);
extern void bio_copy_next_retry(BufferedMenuIo *o);

/* Writes len bytes through the output buffer, flushing it to the next object when full and
   writing large blocks directly. Returns the count, or the error if nothing was written. */
s32 buffer_write(void *bio, u8 *data, s32 len) {
    BufferedMenuIo *buffered = bio;
    MenuIoBuffer *state;
    s32 total = 0;
    s32 space;
    s32 written;

    if (data == 0 || len <= 0) {
        return 0;
    }
    state = buffered->f20;
    if (state == 0 || buffered->f24 == 0) {
        return 0;
    }
    bio_reset_retry_flags(buffered);
loop:
    {
        space = state->f4 - (state->f18 + state->f1C);
        if (space >= len) {
            libc_memcpy(state->f14 + state->f18, data, len);
            state->f18 += len;
            return total + len;
        }
        if (state->f18 != 0) {
            if (space > 0) {
                libc_memcpy(state->f14 + state->f18, data, space);
                data += space;
                len -= space;
                total += space;
                state->f18 += space;
            }
            do {
                written = bio_write(buffered->f24, state->f14 + state->f1C, state->f18);
                if (written <= 0) {
                    bio_copy_next_retry(buffered);
                    if (written < 0) {
                        return total > 0 ? total : written;
                    }
                    if (written == 0) {
                        return total;
                    }
                }
                state->f1C += written;
                state->f18 -= written;
            } while (state->f18 != 0);
        }
        state->f1C = 0;
        if (len < state->f4) {
            goto loop;
        }
        do {
            written = bio_write(buffered->f24, data, len);
            if (written <= 0) {
                bio_copy_next_retry(buffered);
                if (written < 0) {
                    return total > 0 ? total : written;
                }
                if (written == 0) {
                    return total;
                }
            }
            total += written;
            data += written;
            len -= written;
            if (len == 0) {
                return total;
            }
        } while (len >= state->f4);
        goto loop;
    }
}
