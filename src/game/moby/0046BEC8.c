#include "common.h"
#include "names/game.h"

extern u8 *D_00221430;
extern u8 *D_00221420;
extern u8 *D_0022142C;
extern s32 D_00221424;
extern s32 D_00221428;
extern void fill_words(void *, s32, s32);

/* Sets up a block of count words at base: end pointer, start and current pointers, two
 * counters cleared, the block zeroed, and returns the end rounded up to 64 bytes. */
u32 func_0046BEC8(s32 count, u8 *base)
{
    u8 *p = base;
    s32 size = count * 4;
    D_00221430 = p + size;
    D_00221420 = p;
    D_0022142C = p;
    D_00221424 = 0;
    D_00221428 = 0;
    fill_words(p, 0, size);
    return ((u32)(base = D_00221430) + 0x3F) & ~0x3F;
}
