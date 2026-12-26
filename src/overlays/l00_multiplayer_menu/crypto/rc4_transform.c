/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct {
    u32 x;
    u32 y;
    u32 data[256];
} RC4_KEY;

/* Transform len bytes from indata to outdata and save the updated permutation and
 * indices in key. */
void rc4_transform(RC4_KEY *key, u64 len, u8 *indata, u8 *outdata) {
    u32 *permutation;
    u32 x, y, value_x, value_y, index;
    u8 *dst;

    if (len == 0) {
        return;
    }
    permutation = key->data;
    x = (key->x + 1) & 0xff;
    y = key->y;
    value_x = permutation[x];
    do {
        y = (y + value_x) & 0xff;
        value_y = permutation[y];
        permutation[x] = value_y;
        permutation[y] = value_x;
        x = (x + 1) & 0xff;
        index = (value_x + value_y) & 0xff;
        value_x = permutation[x];
        dst = outdata++;
        *dst = *indata++ ^ permutation[index];
    } while (--len);
    key->x = (x - 1) & 0xff;
    key->y = y;
}
