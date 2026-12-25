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
extern u8 D_003CD4C0[];
extern void func_004512D0(u8 *, void *, s32, u8 *, s32);

/* Registers the two 0x40-byte effect records at entry and gives them their first words from the
   arrays first and second. */
void func_00416EC8(Type1 *records, const s32 *words0, const s32 *words1)
{
    s32 remaining;

    func_004512D0(&D_00221288, records, 2, D_003CD4C0, 1);
    for (remaining = 1; remaining >= 0; remaining--) {
        records->f8 = 0;
        records->fC = 0;
        records->f0 = *words0++;
        records->f4 = *words1++;
        records++;
    }
}
