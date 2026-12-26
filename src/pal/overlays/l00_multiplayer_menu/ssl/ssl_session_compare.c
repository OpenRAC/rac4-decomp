/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

typedef struct {
    s32 kind;
    u8 pad04[0x40];
    u32 count;
    u8 bytes[4];
} PacketHashKey;

extern s32 libc_memcmp(const void *first, const void *second, u32 count);

s32 ssl_session_compare(s32 left, s32 right)
{
    const PacketHashKey *first = (const PacketHashKey *)left;
    const PacketHashKey *second = (const PacketHashKey *)right;

    if (first->kind != second->kind || first->count != second->count) {
        return 1;
    }
    return libc_memcmp(first->bytes, second->bytes, first->count);
}

u64 ssl_session_hash(s32 address)
{
    const PacketHashKey *key = (const PacketHashKey *)address;
    s32 second = key->bytes[1];
    u64 fourth = (u64)key->bytes[3] << 24;
    u64 third = (u64)key->bytes[2] << 16;
    u64 first = key->bytes[0];

    return (first | fourth) | (third | (u64)(u32)(second << 8));
}
