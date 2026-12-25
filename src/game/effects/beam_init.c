#include "common.h"
#include "names/game.h"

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

/* Registers the two 0x40-byte beam segments at entry and gives them their first words from the
   arrays first and second. */
void beam_init(Type1 *segments, const s32 *words0, const s32 *words1)
{
    s32 remaining;

    func_004512D0(&D_00221288, segments, 2, D_003CD6A0, 1);
    for (remaining = 1; remaining >= 0; remaining--) {
        segments->f8 = 0;
        segments->fC = 0;
        segments->f0 = *words0++;
        segments->f4 = *words1++;
        segments++;
    }
}

