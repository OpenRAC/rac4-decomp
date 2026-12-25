/* cflags: @ee296 -O2 -G0 -Wa,-G0 */
#include "pal/l00_random.h"
#include "names/pal/levels.h"

/* Fill a 20-byte row with random bytes. */
static inline void fill_random_row(u8 *row)
{
    s32 j;

    for (j = 0; j < 20; j++) {
        row[j] = random_byte_from(dnas_random_mp());
    }
}

/* XOR data with key and, from byte 20 on, the previous 20-byte row's plain bytes; then refill both rows randomly. */
void dnas_decode_rpc_data_mp(u8 *data, u8 *key, u32 len)
{
    u8 rows[2][20];
    u32 i;

    for (i = 0; i < len; i++) {
        if (i < 20) {
            rows[(i / 20) & 1][i % 20] = data[i];
            data[i] ^= key[i % 20];
        } else {
            rows[(i / 20) & 1][i % 20] = data[i];
            data[i] ^= key[i % 20];
            data[i] ^= rows[((i / 20) + 1) & 1][i % 20];
        }
    }
    fill_random_row(rows[0]);
    fill_random_row(rows[1]);
}
