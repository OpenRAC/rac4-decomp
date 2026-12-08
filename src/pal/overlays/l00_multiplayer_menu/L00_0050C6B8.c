/* cflags: @ee296 -O2 -G0 -Wa,-G0 */
#include "pal/l00_random.h"

static inline void fill_random_bytes(u8 *buffer)
{
    s32 i;

    for (i = 0; i < 20; i++) {
        buffer[i] = random_byte();
    }
}

/* XOR the buffer with the key, chaining each 20-byte block with the one before, then refill the history with random bytes. */
void func_L00_0050C6B8(u8 *data, const u8 *key, u32 size)
{
    u8 history[2][20];
    u32 i;

    for (i = 0; i < size; i++) {
        if (i < 20) {
            history[(i / 20) & 1][i % 20] = data[i];
            data[i] ^= key[i % 20];
        } else {
            history[(i / 20) & 1][i % 20] = data[i];
            data[i] ^= key[i % 20];
            data[i] ^= history[(i / 20 + 1) & 1][i % 20];
        }
    }
    fill_random_bytes(history[0]);
    fill_random_bytes(history[1]);
}
