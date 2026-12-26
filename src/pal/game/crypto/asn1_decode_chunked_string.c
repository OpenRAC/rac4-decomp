/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/game.h"

typedef struct {
    u32 flags;
    s32 start;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 error;
} Block;

typedef struct {
    u32 flags;
    s32 (*decode)(Block *, void *);
    s32 f8;
    s32 index;
} Codec;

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

s32 asn1_decode_chunked_string(u32 *size, Codec *codec, void **contexts, s32 offset, u32 available, Stream *stream, u32 flags, s32 *base, s32 *error)
{
    u32 total = *size;
    u32 done = 0;
    u32 remaining;
    s32 result;
    Block block;

    *error = 0;
    if (stream == NULL) {
        return 0x808;
    }
    available = stream->filled - stream->position;
    if ((codec->flags & 0x820) != 0x800 || contexts[codec->index] == NULL || codec->decode == NULL) {
        return 0x804;
    }
    if (available < *size) {
        *size = available;
    }
    block.flags = flags | 0x800;
    block.start = offset + 1;
    block.fC = *base;
    block.f10 = *size - (*base - offset);
    block.f14 = offset;
    block.f18 = *size;
    block.error = 0;
    while (1) {
        result = codec->decode(&block, contexts[codec->index]);
        if (result != 0) {
            if (block.error != 0) {
                *error = block.error;
                asn1_path_pop_component(error);
            }
            return result;
        }
        stream->position += *size;
        offset += *size;
        done += *size;
        result = stream->methods->next(stream, &offset, &available);
        if (result != 0) {
            return result;
        }
        remaining = total - done;
        if (!(block.flags & 0x800)) {
            break;
        }
        if (available < remaining) {
            *size = available;
        } else {
            block.flags &= ~0x800;
            *size = remaining;
        }
        block.f14 = offset;
        block.f18 = *size;
        block.fC = offset;
        block.f10 = *size;
    }
    if (done != total) {
        return 0x804;
    }
    *size = total;
    return 0;
}
