/* cflags: @ee29 -O2 -G0 */
#include "menu_buffered_io.h"
#include "pal/menu_connection.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

extern u8 D_0049E930[];

void *func_L00_005161D8(void)
{
    return D_0049E930;
}

extern void *libc_memcpy(void *, const void *, u32);
extern void bio_reset_retry_flags(BufferedMenuIo *io);
extern void bio_copy_next_retry(BufferedMenuIo *);

/* Read buffered bytes and forward larger reads to the underlying handler. */
s32 buffer_read(BufferedMenuIo *io, u8 *destination, s32 length) {
    MenuIoBuffer *buffer;
    s32 total = 0;
    s32 count;

    if (destination == NULL) {
        return 0;
    }
    buffer = io->f20;
    if (buffer == NULL) {
        return 0;
    }
    if (io->f24 == 0) {
        return 0;
    }
    bio_reset_retry_flags(io);
loop:
    {
        count = buffer->fC;
        if (count != 0) {
            if (length < count) {
                count = length;
            }
            total += count;
            libc_memcpy(destination, buffer->f8 + buffer->f10, count);
            buffer->f10 += count;
            buffer->fC -= count;
            if (length == count) {
                return total;
            }
            length -= count;
            destination += count;
        }
        if (buffer->f0 < length) {
            for (;;) {
                count = func_L00_00516E90__pal(io->f24, destination, length);
                if (count <= 0) {
                    bio_copy_next_retry(io);
                    if (count < 0) {
                        return total > 0 ? total : count;
                    }
                    if (count == 0) {
                        return total;
                    }
                }
                total += count;
                if (length == count) {
                    return total;
                }
                destination += count;
                length -= count;
            }
        }
        count = func_L00_00516E90__pal(io->f24, buffer->f8, buffer->f0);
        if (count <= 0) {
            bio_copy_next_retry(io);
            if (count < 0) {
                return total > 0 ? total : count;
            }
            if (count == 0) {
                return total;
            }
        }
        buffer->fC = count;
        buffer->f10 = 0;
        goto loop;
    }
}
