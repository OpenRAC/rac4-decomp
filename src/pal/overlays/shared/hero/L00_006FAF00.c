#include "common.h"
#include "names/pal/game.h"

typedef struct {
    u8 pad0[0x1CC];
    s32 f1CC;
} Type1;

typedef struct {
    u16 f0[4];
    u16 f8[4];
    u16 f10[4];
    u8 f18 : 4;
    u8 f19[0x3C - 0x19];
    s32 f3C;
    u8 pad40[0x1D8 - 0x40];
    s32 f1D8;
    s32 f1DC;
} Type2;

s32 D_002207CC = 0;
s32 D_002207D0 = 0;
extern u8 D_004CF338[];
extern void copy_aligned(void *, const void *, u32);
extern void func_L00_006FAC10(u8 *output, s32 value, s32 *cursor, s32 width);

/* Closes the packet: keeps its bit count in *last, adds it to the global counters and resets the cursor. */
static inline void func_L00_006FAF00_close(s32 *last, s32 *cursor) {
    *last = *cursor;
    D_002207D0 += 4;
    D_002207CC += 4 + *cursor;
    *cursor = 0;
}

/* Copies three u16 words of src (or D_004CF338) to slot f1D8 % 4 of o, then writes to the bit stream at f19 the
 * positions of the bits of the first word that changed against the previous slot, or its four nibbles when four
 * or more changed, and updates bit slot of f18. */
void func_L00_006FAF00(Type1 *a, u8 *src, s32 n, Type2 *o) {
    s32 slot;
    s32 prev;
    s32 changed;
    s32 saved;
    s32 count;
    s32 i;

    if (a->f1CC != 0) {
        src = D_004CF338;
    }
    slot = o->f1D8 % 4;
    copy_aligned(&o->f0[slot], src + 2, 2);
    if (n >= 8) {
        copy_aligned(&o->f8[slot], src + 6, 2);
        copy_aligned(&o->f10[slot], src + 4, 2);
    } else {
        copy_aligned(&o->f8[slot], D_004CF338 + 6, 2);
        copy_aligned(&o->f10[slot], D_004CF338 + 4, 2);
    }
    saved = o->f3C;
    prev = 0xFFFF;
    if (slot > 0) {
        prev = o->f0[slot - 1];
    }
    count = 0;
    changed = o->f0[slot] ^ prev;
    for (i = 0; i < 16 && count < 4; i++) {
        if ((changed >> i) & 1) {
            if (count != 0) {
                func_L00_006FAC10(o->f19, 0, &o->f3C, 1);
            }
            func_L00_006FAC10(o->f19, i, &o->f3C, 4);
            count++;
        }
    }
    if (count == 0) {
        o->f18 &= ~(1 << slot);
    } else {
        if (count >= 4) {
            o->f3C = saved;
            func_L00_006FAC10(o->f19, o->f0[slot] >> 12, &o->f3C, 4);
            func_L00_006FAC10(o->f19, 0, &o->f3C, 1);
            func_L00_006FAC10(o->f19, (o->f0[slot] & 0xF00) >> 8, &o->f3C, 4);
            func_L00_006FAC10(o->f19, 0, &o->f3C, 1);
            func_L00_006FAC10(o->f19, (o->f0[slot] & 0xF0) >> 4, &o->f3C, 4);
            func_L00_006FAC10(o->f19, 0, &o->f3C, 1);
            func_L00_006FAC10(o->f19, o->f0[slot] & 0xF, &o->f3C, 4);
        } else {
            func_L00_006FAC10(o->f19, 1, &o->f3C, 1);
        }
        o->f18 |= 1 << slot;
    }
    o->f1D8++;
    if ((o->f1D8 & 3) == 0) {
        func_L00_006FAF00_close(&o->f1DC, &o->f3C);
    } else {
        o->f1DC = -1;
    }
}
