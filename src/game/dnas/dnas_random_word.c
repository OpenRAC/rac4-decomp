/* cflags: @ee296 -O2 -G0 -Wa,-G0 */
#include "common.h"
#include "names/game.h"
s32 dnas_random(void);
/* Writes a random 32-bit word, built from four random bytes, to *word_out. Returns 0. */
s32 dnas_random_word(u32 *word_out) {
    u8 byte[4];
    byte[0] = 0;
    byte[0] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
    *word_out = byte[0] << 24;
    byte[0] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
    *word_out |= byte[0] << 16;
    byte[0] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
    *word_out |= byte[0] << 8;
    byte[0] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
    *word_out |= byte[0];
    return 0;
}
