#include "common.h"

typedef struct {
    s32 f0;
    s32 f4;
    u8 f8;
    u8 pad[3];
    s32 fC;
    u8 rest[0x30];
} Type1;

extern u8 D_00221288;
extern u8 D_003CD6A0[];
extern void func_004512D0(u8 *, void *, s32, u8 *, s32);

void func_0041D560(Type1 *entry, const s32 *first, const s32 *second)
{
    s32 remaining;

    func_004512D0(&D_00221288, entry, 2, D_003CD6A0, 1);
    for (remaining = 1; remaining >= 0; remaining--) {
        entry->f8 = 0;
        entry->fC = 0;
        entry->f0 = *first++;
        entry->f4 = *second++;
        entry++;
    }
}

