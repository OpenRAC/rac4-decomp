#include "common.h"

typedef struct {
    u8 pad0[0xB];
    u8 fB;
} Type1;

typedef struct {
    u8 pad0[0x10];
    Type1 *f10[0x25];
    s32 fA4;
} Type2;

/* Return whether any entry in the list has its byte at offset 0x0B clear. */
s32 func_L01_0055B760(void *arg0, const Type2 *arg1)
{
    s32 value = arg1->fA4;
    s32 index = 0;
    Type1 *const *entry;

    if (value > 0) {
        s64 limit = value;

        entry = arg1->f10;
        do {
            index++;
            value = (*entry)->fB;
            if (value == 0) {
                return 1;
            }
            entry++;
        } while (index < limit);
    }
    return 0;
}
