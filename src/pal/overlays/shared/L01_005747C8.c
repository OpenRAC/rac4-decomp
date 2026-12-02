#include "common.h"

enum {
    BUCKET_COUNT = 0x1000,
    END_OF_CHAIN = 0x801,
    ENTRY_SIZE = 0x30,
    ENTRY_KEY_OFFSET = 0x20,
    ENTRY_NEXT_OFFSET = 0x26
};

extern u16 D_24D120[];
extern u8 D_24F120[];

/* An out-of-range bucket counts as a hit. Return the index only on a key match. */
s32 func_L01_005747C8(u16 bucket, s32 key, u16 *found)
{
    u16 entry;

    if (bucket >= BUCKET_COUNT)
        return 1;

    entry = D_24D120[bucket];
    if (entry != END_OF_CHAIN) {
        u32 table = (u32)D_24F120;
        u32 keys = table + ENTRY_KEY_OFFSET;
        do {
            s32 offset = entry * ENTRY_SIZE;

            if (*(const s32 *)(offset + keys) == key) {
                if (found != NULL)
                    *found = entry;
                return 1;
            }
            entry = *(const u16 *)(offset + table + ENTRY_NEXT_OFFSET);
        } while (entry != END_OF_CHAIN);
    }

    return 0;
}
