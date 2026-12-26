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
    state = buffered->buffer_state;
    if (state == 0 || buffered->next == 0) {
        return 0;
    }
    bio_reset_retry_flags(buffered);
loop:
    {
        space = state->output_size - (state->output_length + state->output_offset);
        if (space >= len) {
            libc_memcpy(state->output_data + state->output_length, data, len);
            state->output_length += len;
            return total + len;
        }
        if (state->output_length != 0) {
            if (space > 0) {
                libc_memcpy(state->output_data + state->output_length, data, space);
                data += space;
                len -= space;
                total += space;
                state->output_length += space;
            }
            do {
                written = bio_write(buffered->next, state->output_data + state->output_offset, state->output_length);
                if (written <= 0) {
                    bio_copy_next_retry(buffered);
                    if (written < 0) {
                        return total > 0 ? total : written;
                    }
                    if (written == 0) {
                        return total;
                    }
                }
                state->output_offset += written;
                state->output_length -= written;
            } while (state->output_length != 0);
        }
        state->output_offset = 0;
        if (len < state->output_size) {
            goto loop;
        }
        do {
            written = bio_write(buffered->next, data, len);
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
        } while (len >= state->output_size);
        goto loop;
    }
}
