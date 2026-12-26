#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L01_003F1188 (src/levels/shared/L01_003EB9C8.c, GPL-3.0), the same code in both games. */

extern u8 level_bss_end[];
extern u8 D_00222080[];
extern void mem_clear_quadword_pairs(void *, s32);
/* Zeroes the memory between two level symbols, with the fast 16-byte clear when both are
   aligned. */
void level_bss_clear(void) {
    s32 byte_count = level_bss_end - D_00222080;
    if ((byte_count & 0xF) == 0 && ((u32)D_00222080 & 0xF) == 0) {
        mem_clear_quadword_pairs(D_00222080, byte_count);
    } else {
        s32 i;
        for (i = 0; i < level_bss_end - D_00222080; i++) {
            D_00222080[i] = 0;
        }
    }
}
