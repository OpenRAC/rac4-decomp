/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
/* Not matched: PAL SCES_532.85.
 * BYTES 1/892 (1 words differ).
 * At +0x70 retail has bne with the delay slot lw $v0,0x61AC($s5); we emit bnel with the same
 * delay slot, a likely-branch choice of the delay-slot filler. Everything else is identical.
 * Reproduce: python3 tools/check_func.py --version pal func_003F99D0 nonmatching/pal/game/func_003F99D0.c --diff
 */
#include "common.h"

typedef struct Block {
    struct Block *next;
    u32 base;
    u16 size;
    u16 shift;
    u16 freeCount;
    u16 count;
    u32 bits[1];
} Block;

extern u32 D_0035618C;
extern u32 D_00356190;
extern u32 D_003561A0;
extern u32 D_003561A4;
extern Block **D_003561AC;
extern s32 D_003561E4;
extern u32 D_003561FC;

extern u32 func_003F97C0(u32);
extern Block *func_003F9D50(s32);
extern void func_003FA5F0(u32);
extern void func_0011A518(void *, s32, s32);

// Takes a fresh page, cuts it into slots of 1 << shift bytes and puts the new block at the head of the size's list.
static inline s32 func_003F99D0_grow(s32 shift)
{
    u32 mem;
    s32 header;
    Block *b;
    s32 count;
    s32 i;

    mem = func_003F97C0(D_0035618C);
    if (mem == 0) {
        return 0;
    }
    D_003561FC -= D_0035618C;
    header = ((((D_0035618C >> shift) + 31) >> 5) << 2) + 16;
    b = (Block *)mem;
    if (header * 2 < (1 << shift)) {
        b = func_003F9D50(header);
        if (b == 0) {
            func_003FA5F0(mem);
            return 0;
        }
    }
    b->shift = shift;
    b->size = 1 << shift;
    b->freeCount = b->count = D_0035618C >> shift;
    count = b->count;
    b->base = mem;
    for (i = 0; (u32)(count - i) >= 32; i += 32) {
        b->bits[(u32)i >> 5] = -1;
    }
    for (; i < count; i++) {
        b->bits[(u32)i >> 5] |= 1 << (i & 31);
    }
    if ((u32)b == b->base) {
        for (i = 0; header > 0; i++) {
            b->bits[(u32)i >> 5] &= ~(1 << (i & 31));
            header -= 1 << shift;
            b->freeCount--;
            b->count--;
        }
    }
    D_003561AC[((mem + D_003561A0) >> D_00356190) - D_003561A4] = b;
    b->next = D_003561AC[shift];
    D_003561AC[shift] = b;
    return 1;
}

// Takes one slot of 1 << shift bytes from the first block on the size's list, growing the list when it is empty.
u32 func_003F99D0(u32 size)
{
    s32 shift;
    u32 n;
    Block *b;
    u32 *w;
    u32 word;
    u32 mask;
    u32 bit;

    if (size < 16) {
        size = 16;
    }
    shift = 1;
    for (n = (size - 1) >> 1; n != 0; n >>= 1) {
        shift++;
    }
    if (D_003561AC[shift] == 0 && !func_003F99D0_grow(shift)) {
        return 0;
    }
    b = D_003561AC[shift];
    w = b->bits;
    while ((word = *w) == 0) {
        w++;
    }
    mask = 1;
    bit = 0;
    while (!(word & mask)) {
        mask <<= 1;
        bit++;
    }
    *w = word ^ mask;
    if (--b->freeCount == 0) {
        D_003561AC[shift] = b->next;
        b->next = 0;
    }
    bit += (w - b->bits) * 32;
    bit <<= b->shift;
    if (D_003561E4 != 0) {
        func_0011A518((void *)(b->base + bit), 0xD0, b->size);
    }
    D_003561FC += b->size;
    return b->base + bit;
}
