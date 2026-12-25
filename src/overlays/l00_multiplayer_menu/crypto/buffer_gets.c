/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct Stream {
    s32 size;
    s32 unk4;
    char *buf;
    s32 count;
    s32 pos;
} Stream;

typedef struct File {
    u8 pad0[0x20];
    Stream *stream;
    s32 handle;
} File;

extern void bio_reset_retry_flags(File *f);
extern s32 func_L00_00516990(s32 handle, char *buf, s32 size);
extern void bio_copy_next_retry(File *f);

/* Reads one line of at most size-1 bytes from the filter's buffer into out, refilling it from
   the underlying handle, and null-terminates it. Returns the byte count, or the read error if
   nothing was read. */
s32 buffer_gets(File *bio, char *out, s32 size) {
    Stream *buffer;
    s32 total;
    s32 found_newline;
    s32 i;
    char *data;

    size--;
    total = 0;
    buffer = bio->stream;
    bio_reset_retry_flags(bio);
    for (;;) {
        if (buffer->count > 0) {
            data = buffer->buf + buffer->pos;
            found_newline = 0;
            for (i = 0; i < buffer->count && i < size; i++) {
                *out = data[i];
                out++;
                if (data[i] == '\n') {
                    found_newline = 1;
                    i++;
                    break;
                }
            }
            buffer->count -= i;
            buffer->pos += i;
            total += i;
            size -= i;
            if (found_newline || i == size) {
                *out = 0;
                return total;
            }
        } else {
            i = func_L00_00516990(bio->handle, buffer->buf, buffer->size);
            if (i <= 0) {
                bio_copy_next_retry(bio);
                if (i < 0) {
                    if (total > 0) {
                        return total;
                    }
                    return i;
                }
                if (i == 0) {
                    return total;
                }
            }
            buffer->count = i;
            buffer->pos = 0;
        }
    }
}
