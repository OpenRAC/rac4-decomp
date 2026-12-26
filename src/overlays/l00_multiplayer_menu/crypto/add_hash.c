/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

typedef struct {
    const char *shortName;
    const char *longName;
    s32 id;
    s32 length;
    const u8 *data;
} TaggedValue;

typedef struct {
    s32 tag;
    const TaggedValue *value;
} TaggedKey;

extern u64 lh_string_hash(s32 address);

/* Hashes a tagged key by its data, one of its names or its id; the tag goes into the top two bits. */
u64 add_hash(s32 address)
{
    const TaggedKey *key = (const TaggedKey *)address;
    const TaggedValue *value = key->value;
    s32 i;
    unsigned long hash = 0;
    const u8 *data;

    switch (key->tag) {
    case 0:
        hash = (s32)((u32)value->length << 20);
        data = value->data;
        for (i = 0; i < value->length; ++i) {
            hash ^= data[i] << ((i * 3) % 24);
        }
        break;
    case 1:
        hash = lh_string_hash((s32)value->shortName);
        break;
    case 2:
        hash = lh_string_hash((s32)value->longName);
        break;
    case 3:
        hash = value->id;
        break;
    }
    hash &= 0x3FFFFFFF;
    hash |= (s32)((u32)key->tag << 30);
    return hash;
}
