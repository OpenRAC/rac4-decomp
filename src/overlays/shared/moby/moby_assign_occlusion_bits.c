#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
extern void func_L00_005BCAE0(void *, s32, s32);
extern u8 *moby_array;
extern u8 *moby_array_last;
extern s16 D_00240000[];
extern u8 *moby_occlusion_pairs;
s32 moby_occlusion_pair_count = 0;
/* Gives every moby its occlusion bit from the level's (bit index, id) pairs; mobys use 0x7F80
   when there are no pairs, and all of them do if any moby has no pair. */
void moby_assign_occlusion_bits(void) {
    s32 missing_count;
    s16 *table;
    u8 *moby;
    u8 *scan;
    u8 *reset;
    s32 pairs_left;
    s32 pair_count;
    u8 *pair;
    if (moby_occlusion_pair_count == 0) {
        moby = moby_array;
        if (moby != moby_array_last) {
            do {
                *(u16 *)(moby + 0x2E) = 0x7F80;
                moby += 0x100;
            } while (moby != moby_array_last);
        }
    }
    table = D_00240000;
    missing_count = 0;
    func_L00_005BCAE0(table, -1, 0x2000);
    pair_count = moby_occlusion_pair_count;
    pair = moby_occlusion_pairs;
    if (pair_count > 0) {
        pairs_left = pair_count;
        do {
            u32 offset = *(s16 *)(pair + 2) + 0x400;
            if (offset < 0x1000U) table[offset] = *(u16 *)pair;
            pairs_left--;
            pair += 4;
        } while (pairs_left != 0);
    }
    scan = moby_array;
    while (scan[0x20] != 0xFF) {
        if (*(u16 *)(scan + 0x2E) != 0x7F80) {
            s32 offset = *(s16 *)(scan + 0xB2) + 0x400;
            s16 value;
            if (offset < 0x1000 && (value = table[offset]) >= 0) {
                *(u16 *)(scan + 0x2E) = ((value >> 3) << 8) | (1 << (value & 7));
            } else {
                *(u16 *)(scan + 0x2E) = 0x7F80;
                missing_count++;
            }
        }
        scan += 0x100;
    }
    if (missing_count != 0) {
        reset = moby_array;
        while (reset[0x20] != 0xFF) {
            *(u16 *)(reset + 0x2E) = 0x7F80;
            reset += 0x100;
        }
    }
}
