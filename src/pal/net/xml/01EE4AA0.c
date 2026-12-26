/* cflags: @ee296 -Os -G0 */
#include "common.h"
#include "pal/network_setup.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad00[0x14];
    u8 *buffer;
    s32 capacity, used;
    u8 pad20[8];
    s32 retain, consumed;
    u8 pad30[4];
    u32 count, index;
    s32 hasReferences;
    u8 **references;
} Reader;

extern u32 libc_strlen(const char *);
extern void *libc_memmove(u8 *, u8 *, s32);
extern void libc_memcpy(u8 *, u8 *, s32);
extern void *(*xml_allocate_callback[])(s32);
extern void (*xml_free_func[])(u8 *);
extern s32 xml_parse(Reader *, u8 *, s32);

/* Append text, preserving references into the retained portion of the buffer. */
s32 func_01EE4AA0__pal(void *context, u8 *text, s32 length, s32 unused)
{
    Reader *reader = context;
    u8 *start;

    if (!text)
        return 0;
    if (!length)
        length = libc_strlen((const char *)text);
    if (reader->buffer) {
        s32 keep, extra;
        s32 adjustment = 0;
        if (reader->retain) {
            keep = reader->used - reader->consumed;
            if (reader->consumed) {
                libc_memmove(reader->buffer, reader->buffer + reader->consumed, keep);
                reader->used -= reader->consumed;
                adjustment = -reader->consumed;
                reader->consumed = 0;
            }
        } else {
            reader->used = 0;
            keep = 0;
        }
        extra = length - (reader->capacity - reader->used);
        if (extra > 0) {
            start = xml_allocate_callback[0](reader->capacity + extra);
            if (!start)
                return 1;
            adjustment += (s32)start - (s32)reader->buffer;
            if (keep)
                libc_memcpy(start, reader->buffer, keep);
            libc_memcpy(start + keep, text, length);
            xml_free_func[0](reader->buffer);
            reader->buffer = start;
            start += keep;
            reader->capacity += extra;
        } else {
            start = reader->buffer + keep;
            libc_memcpy(start, text, length);
        }
        if (reader->hasReferences) {
            u32 i;
            for (i = 0; i < reader->count * 2; i++) {
                if (reader->references[i])
                    reader->references[i] += adjustment;
            }
        }
    } else {
        s32 capacity = length < 256 ? 256 : length;
        start = xml_allocate_callback[0](capacity);
        if (!start)
            return 1;
        libc_memcpy(start, text, length);
        reader->buffer = start;
        reader->capacity = capacity;
    }
    reader->used += length;
    return xml_parse(reader, start, length);
}
