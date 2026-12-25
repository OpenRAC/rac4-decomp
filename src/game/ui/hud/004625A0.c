#include "common.h"

extern s32 func_00469C40();
extern s32 D_21DA24;
extern s32 D_23F43C[];

/* Unpacks HUD bank `bank` from the loaded archive into `dest` (rounded up to 16 bytes, skipped
   when that is zero) and clears the header's entry for the bank. */
void func_004625A0(s32 bank, s32 dest) {
    s32 aligned_dest;
    s32 archive;
    s32 entry;

    aligned_dest = (dest + 0xF) & 0xFFFFFFF0;
    if (aligned_dest != 0) {
        archive = D_21DA24;
        entry = bank + 1;
        func_00469C40(*(s32 *)(archive + (entry << 3) + 0x20) + archive, aligned_dest);
    }
    *(s32 *)(D_23F43C[0] + (bank << 2) + 0x74) = 0;
}
