/* cflags: @ee296 -O2 -G0 -Wa,-G0 */
#include "common.h"
s32 func_003F6188(void);

static inline void fill_random(u8 *p) {
    s32 i;

    for (i = 0; i < 20; i++) {
        p[i] = (u32)((f32)func_003F6188() / 2147483520.0f * 256.0f);
    }
}

void func_003F58C8__pal(u8 *buf, u8 *key, u32 len) {
    u8 hist[2][20];
    u32 i;

    for (i = 0; i < len; i++) {
        if (i < 20) {
            hist[(i / 20) & 1][i % 20] = buf[i];
            buf[i] ^= key[i % 20];
        } else {
            hist[(i / 20) & 1][i % 20] = buf[i];
            buf[i] ^= key[i % 20];
            buf[i] ^= hist[((i / 20) + 1) & 1][i % 20];
        }
    }
    fill_random(hist[0]);
    fill_random(hist[1]);
}
