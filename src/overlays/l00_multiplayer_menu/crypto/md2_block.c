#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void libc_memset(void *, s32, s32);
extern s32 md2_sbox[];
typedef struct { s32 v[16]; } Blk64;

/* Runs the MD2 compression on a 16-byte block: updates the checksum, mixes the 48-word work area
   over 18 rounds, keeps the new state and wipes the rest. */
void md2_block(void *ctx, u8 *block) {
    s32 work[48];
    u32 *checksum = (u32 *)((u8 *)ctx + 0x14);
    u32 *state = (u32 *)((u8 *)ctx + 0x54);
    u32 t;
    s32 i;
    s32 j;

    j = checksum[15];
    for (i = 0; i < 16; i++) {
        t = block[i];
        work[i] = state[i];
        work[i + 16] = t;
        work[i + 32] = t ^ state[i];
        checksum[i] ^= md2_sbox[t ^ j];
        j = checksum[i];
    }
    t = 0;
    for (i = 0; i < 18; i++) {
        for (j = 0; j < 48; j += 8) {
            work[j] ^= md2_sbox[t];
            work[j + 1] ^= md2_sbox[work[j]];
            work[j + 2] ^= md2_sbox[work[j + 1]];
            work[j + 3] ^= md2_sbox[work[j + 2]];
            work[j + 4] ^= md2_sbox[work[j + 3]];
            work[j + 5] ^= md2_sbox[work[j + 4]];
            work[j + 6] ^= md2_sbox[work[j + 5]];
            work[j + 7] ^= md2_sbox[work[j + 6]];
            t = work[j + 7];
        }
        t = (t + i) & 0xFF;
    }
    *(Blk64 *)state = *(Blk64 *)work;
    libc_memset(work, 0, 0xC0);
}
