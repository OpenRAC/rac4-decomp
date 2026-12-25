#include "common.h"

typedef struct {
    s32 f00;
    u8 pad04[0x2C];
} Record;

extern Record D_003E2F48[];

/* Returns the index of the record among 189 in D_003E2F48 whose first word equals the key, or 0
   if none does. The first argument is unused. */
s32 func_0054AB40(s32 unused, s32 key)
{
    Record *entry = D_003E2F48;
    s32 i;

    for (i = 0; i < 189; i++, entry++) {
        if (entry->f00 == key) {
            return i;
        }
    }
    return 0;
}
