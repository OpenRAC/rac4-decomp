/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004D4478 (src/levels/39_multiplayer_menu/L39_004D4478.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void func_L00_005336A0(s32, s32, s32, u32);

extern void func_L00_00510248(u32 *, u8 *);
extern s32 func_L00_0050DAA0(s32, s32, u8 *, s32);
extern s32 func_L00_0050DDB8(s32, s32, s32, s32, s32, s32, s32);
extern s32 func_L00_0050CA78(void);

/* Unpack size bytes from input with the supplied key material. Copy the
 * payload into dst within capacity, set length and return zero or -1. */
s32 func_L00_00510278(u8 *dst, u32 capacity, u32 *length, s32 input, u32 size, s32 wrapped_key, s32 key) {
    u8 key_material[32];
    u8 *payload;
    u8 *q;
    u32 i;
    s32 j;
    s32 ret = -1;

    i = 0;
    DNAS_BEGIN(func_L00_00510278, 0, func_L00_005336A0);
    if (capacity >= size
        && func_L00_0050DAA0(wrapped_key, key, key_material, 4) >= 0
        && func_L00_0050DDB8(input, (s32)key_material, (s32)(key_material + 8), (s32)(key_material + 16), (s32)dst, (s32)(key_material + 24), size >> 3) >= 0) {
        payload = dst + 0x20;
        if (func_L00_0050DDB8((s32)payload, (s32)dst, (s32)(dst + 8), (s32)(dst + 16), (s32)payload, (s32)(dst + 24), (size - 0x20) >> 3) >= 0) {
            func_L00_00510248(length, payload);
            if (*length + 0x28 <= capacity) {
                for (i = 0; i < *length; i++) {
                    dst[i] = dst[i + 0x28];
                }
                ret = 0;
            }
        }
    }
    q = key_material;
    for (j = 0; j < 32; j++) {
        q[j] = (u32)((f32)func_L00_0050CA78() / 2147483520.0f * 256.0f);
    }
    DNAS_END(func_L00_00510278, 0, func_L00_005336A0);
    return ret;
}
