/* cflags: @ee29 */
#include "common.h"

typedef struct {
    s32 f0;
    s32 f4;
    u8 pad8[0x10];
} Type1;

extern u8 D_003DD520[];

/* Find the record with both keys or return the table's first record. */
Type1 *func_004FBF90(s32 arg0, s32 arg1) {
    Type1 *entry = (Type1 *)D_003DD520;
    Type1 *end = entry + 30;

    do {
        if (entry->f0 == arg0 && entry->f4 == arg1) {
            return entry;
        }
        entry++;
    } while ((s32)entry < (s32)end);
    return (Type1 *)D_003DD520;
}
