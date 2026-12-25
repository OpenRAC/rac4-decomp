/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x40];
    s32 f40;
    char _p44[0x100];
    s32 f144;
};

s32 libc_memset(void *, s32, s32);

/* Resets the record: clears its name and address and sets the number at 0x40 to -1. */
void func_01EEDA60(Type1 *record) {
    record->f40 = -1;
    record->f144 = 0;
    libc_memset((void *)((u8 *)record + 0x44), 0, 0x100);
    libc_memset(record, 0, 0x40);
}
