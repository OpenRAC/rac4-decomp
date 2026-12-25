/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"
#include "dnas.h"
#include "names/game.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void func_00404B10(s32, s32, s32, u32);

/* one step's two operands of func_003F40C8 */
typedef struct {
    u8 first[8];
    u8 second[8];
} StepPair;

extern s32 D_003C5A10;
extern u8 D_003CF320[32];
extern u8 D_003CF340[8];
extern u8 D_003CF348[8];
extern s32 func_003F3970(u8 *, u8 *, s32);
extern s32 func_003F3E30(u8 *);
extern s32 func_003F40C8(StepPair *, u8 *, u8 *, u8 *, u8 *, u8 *);
extern s32 func_003F7208(void *, void *, void *, void *, s32);
extern void func_003F7890(void *, s32, u8 *);
extern s32 dnas_random(void);

/* Copy n bytes from the source to the destination. */
static __inline__ void copy(u8 *dst, u8 *src, s32 n) {
    s32 i;
    for (i = 0; i < n; i++) {
        dst[i] = src[i];
    }
}

/* Fill n bytes at dst from the DNAS random generator. */
static __inline__ void randfill(u8 *dst, u32 n) {
    u32 i;
    for (i = 0; i < n; i++) {
        dst[i] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
    }
}

/* Derive the 32-byte device key at out from the device record and the library's sealed keys. Return
 * zero, -8 when the service is not running or -0x191. */
s32 func_003F4520(u8 *out) {
    u8 sealed[32];
    u8 iv[8];
    u8 id[8];
    u8 key[8];
    u8 record[168];
    u8 pairs[128];
    u8 device[16];
    u8 hash[20];
    u8 keys[32];
    s32 ret;

    __builtin_memcpy(sealed, D_003CF320, 32);
    __builtin_memcpy(iv, D_003CF340, 8);
    __builtin_memcpy(key, D_003CF348, 8);
    DNAS_BEGIN(func_003F4520, 0, func_00404B10);
    if (D_003C5A10 != 1) {
        ret = -8;
        goto cleanup;
    }
    if (func_003F7208(sealed, key, keys, iv, 4) < 0) {
        ret = -0x191;
        goto cleanup;
    }
    if (func_003F3970(key, id, 1) < 0) {
        ret = -0x191;
        goto cleanup;
    }
    if (func_003F3E30(device) < 0) {
        ret = -0x191;
        goto cleanup;
    }
    copy(record, device, 16);
    copy(record + 16, device + 12, 4);
    copy(record + 20, device + 8, 4);
    copy(record + 24, device + 4, 4);
    copy(record + 28, device, 4);
    copy(record + 32, record, 32);
    copy(record + 64, record, 32);
    copy(record + 96, record, 32);
    copy(record + 128, record, 32);
    copy(record + 160, record, 8);
    if (func_003F7208(record, keys + 16, pairs, keys + 24, 16) < 0) {
        ret = -0x191;
        goto cleanup;
    }
    func_003F7890(record, 168, hash);
    if (func_003F40C8((StepPair *)pairs, record, keys, keys + 8, id, hash) < 0) {
        ret = -0x191;
        goto cleanup;
    }
    copy(out, record + 136, 32);
    ret = 0;
cleanup:
    randfill(record, 168);
    randfill(keys, 32);
    randfill(pairs, 128);
    randfill(device, 16);
    randfill(id, 8);
    randfill(hash, 20);
    DNAS_END(func_003F4520, 0, func_00404B10);
    return ret;
}
