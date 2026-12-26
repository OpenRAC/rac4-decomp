/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* RAC3 reference: OpenRAC/rac3-decomp func_L39_004E0748. */
#include "common.h"
#include "names/pal/levels.h"

typedef struct {
    const char *shortName;
    const char *longName;
    s32 id;
    s32 length;
    const u8 *data;
} PalTaggedValue;

typedef struct {
    s32 tag;
    const PalTaggedValue *value;
} PalTaggedKey;

extern u64 lh_string_hash(s32 address);

u64 add_hash(s32 address)
{
    const PalTaggedKey *key = (const PalTaggedKey *)address;
    const PalTaggedValue *value = key->value;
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
