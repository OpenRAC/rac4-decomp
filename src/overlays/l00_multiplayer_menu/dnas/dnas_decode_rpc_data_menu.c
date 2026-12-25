/* cflags: @ee296 -O2 -G0 -Wa,-G0 */
#include "common.h"
#include "names/levels.h"

extern s32 dnas_random_menu(void);

static inline u32 random_byte_from(s32 value)
{
    return (u32)((f32)value / 2147483520.0f * 256.0f);
}

static inline u32 random_byte(void)
{
    return random_byte_from(dnas_random_menu());
}

static inline void fill_random_bytes(u8 *buffer)
{
    s32 i;

    for (i = 0; i < 20; i++) {
        buffer[i] = random_byte();
    }
}

/* XORs a buffer with a 20-byte key, also chaining each 20-byte block with the block before it,
   then overwrites the history with random bytes. */
void dnas_decode_rpc_data_menu(u8 *data, const u8 *key, u32 size)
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
