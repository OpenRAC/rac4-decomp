#include "common.h"

/* Calls func_00159A00 with (word 8, 2, src), (word 0, 1, src) and (word 0x10, 5, src) of 24-byte entries at D_001C2040 + 0xC430 (first by arg0, then by arg0 folded to 0..19, 0 from 40 up) and after each call copies words from src into D_001CEBF0, D_001CF858 and D_001CFAF8 up to the next table. */

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
} Entry18;

typedef struct {
    u8 pad0[0xC430];
    Entry18 entries[1];
} BigC20C0;

extern BigC20C0 D_001C2040;
extern s32 D_001CEBF0[];
extern s32 D_001CF858[];
extern s32 D_001CFAF8[];
extern s32 D_001D21E8[];

extern void func_00159A00(s32 arg0, s32 arg1, s32 arg2);

static inline void copy_words(s32 *src, s32 *dst, s32 *end) {
    while (dst != end) {
        *dst++ = *src++;
    }
}

/* Reads three groups of sectors (2, 1 and 5) listed in the disc table for entry 'index' and
   copies each into its own global table. The last two reads use the index folded to 0-19 (0 from
   40 up). */
void func_00159AB0(s32 index, s32 *buffer) {
    s32 folded_index;

    folded_index = index;
    if (folded_index >= 40) {
        folded_index = 0;
    } else if (folded_index >= 20) {
        folded_index -= 20;
    }
    func_00159A00(D_001C2040.entries[index].f8, 2, (s32)buffer);
    copy_words(buffer, D_001CEBF0, D_001CF858);
    func_00159A00(D_001C2040.entries[folded_index].f0, 1, (s32)buffer);
    copy_words(buffer, D_001CF858, D_001CFAF8);
    func_00159A00(D_001C2040.entries[folded_index].f10, 5, (s32)buffer);
    copy_words(buffer, D_001CFAF8, D_001D21E8);
}
