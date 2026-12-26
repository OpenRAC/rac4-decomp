#include "common.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0xB];
    u8 is_stopped;
} Type1;

typedef struct {
    u8 pad0[0x10];
    Type1 *ribbons[0x25];
    s32 count;
} Type2;

/* Return whether any entry in the list has its byte at offset 0x0B clear. */
s32 ribbon_group_is_any_running(void *arg0, const Type2 *arg1)
{
    s32 value = arg1->count;
    s32 index = 0;
    Type1 *const *entry;

    if (value > 0) {
        s64 limit = value;

        entry = arg1->ribbons;
        do {
            index++;
            value = (*entry)->is_stopped;
            if (value == 0) {
                return 1;
            }
            entry++;
        } while (index < limit);
    }
    return 0;
}
