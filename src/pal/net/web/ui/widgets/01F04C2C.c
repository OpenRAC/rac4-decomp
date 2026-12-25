/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

typedef struct {
    s32 f0[10];
    s32 f28;
    s32 f2C[10];
    s32 f54;
} NetworkRecord;

void func_01F04C40__pal(NetworkRecord *record);

/* Reset the network record. */
void func_01F04C2C__pal(NetworkRecord *record)
{
    func_01F04C40__pal(record);
}

/* Clear both banks and their counts. */
void func_01F04C40__pal(NetworkRecord *record)
{
    s32 i;

    for (i = 0; i < 10; i++) {
        record->f0[i] = 0;
        record->f2C[i] = 0;
    }
    record->f28 = 0;
    record->f54 = 0;
}
