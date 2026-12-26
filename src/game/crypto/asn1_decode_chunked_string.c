/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/game.h"

/* PAL donor: src/pal/game/crypto/asn1_decode_chunked_string.c at 3323b240. */

typedef struct {
    u32 flags;
    s32 start;
    s32 f8;
    s32 content;
    s32 content_length;
    s32 encoding;
    s32 encoding_length;
    s32 error;
} Asn1Value;

typedef struct {
    u32 flags;
    s32 (*handler)(Asn1Value *, void *);
    s32 f8;
    s32 slot_index;
} Asn1Item;

typedef struct Stream Stream;
typedef struct {
    s32 (*next)(Stream *, s32 *, u32 *);
} StreamMethods;

struct Stream {
    StreamMethods *methods;
    u8 pad4[0xC];
    s32 filled;
    s32 position;
};

extern void asn1_path_pop_component(s32 *);

/* Passes a value larger than the stream buffer to the item's handler one piece at a time,
   refilling from the stream between calls. Returns 0x808 without a stream, 0x804 when it cannot
   be done, or the handler's or stream's error. */
s32 asn1_decode_chunked_string(u32 *size, Asn1Item *item, void **slots, s32 data, u32 available, Stream *stream, u32 flags, s32 *content, s32 *error_path) {
    u32 total_size = *size;
    u32 done = 0;
    u32 remaining;
    s32 result;
    Asn1Value value;

    *error_path = 0;
    if (stream == NULL) {
        return 0x808;
    }
    available = stream->filled - stream->position;
    if ((item->flags & 0x820) != 0x800 || slots[item->slot_index] == NULL || item->handler == NULL) {
        return 0x804;
    }
    if (available < *size) {
        *size = available;
    }
    value.flags = flags | 0x800;
    value.start = data + 1;
    value.content = *content;
    value.content_length = *size - (*content - data);
    value.encoding = data;
    value.encoding_length = *size;
    value.error = 0;
    while (1) {
        result = item->handler(&value, slots[item->slot_index]);
        if (result != 0) {
            if (value.error != 0) {
                *error_path = value.error;
                asn1_path_pop_component(error_path);
            }
            return result;
        }
        stream->position += *size;
        data += *size;
        done += *size;
        result = stream->methods->next(stream, &data, &available);
        if (result != 0) {
            return result;
        }
        remaining = total_size - done;
        if (!(value.flags & 0x800)) {
            break;
        }
        if (available < remaining) {
            *size = available;
        } else {
            value.flags &= ~0x800;
            *size = remaining;
        }
        value.encoding = data;
        value.encoding_length = *size;
        value.content = data;
        value.content_length = *size;
    }
    if (done != total_size) {
        return 0x804;
    }
    *size = total_size;
    return 0;
}
