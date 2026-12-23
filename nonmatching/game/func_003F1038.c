/* Not matching yet: BYTES 30/2368 (9 words differ) (tools/try_func.py func_003F1038 --diff). Not part of the build. */
/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"
#include "dnas.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void func_003F9208(s32, s32, s32, u32);

extern u8 D_003CF1D0[];
extern u8 D_003CF1E8[];
extern u8 D_003CF200[];
extern u8 D_003CF218[];
extern s32 func_003F61F0(void);
extern s32 func_003F6188(void);
extern s32 func_003F6278(void *);
extern s32 func_0011A2DC(const void *, const void *, u32);
extern s32 func_003F8070(u8 *, s32, u32 *, u8 *);
extern s32 func_003F9498(u8 *, s32, u8 *, u8 *);

/* Copy n bytes from the source to the destination. */
static __inline__ void copy(u8 *dst, u8 *src, u32 n) {
    u32 i;
    for (i = 0; i < n; i++) {
        dst[i] = src[i];
    }
}

/* Clear n bytes at dst. */
static __inline__ void clear(u8 *dst, u32 n) {
    u32 i;
    for (i = 0; i < n; i++) {
        dst[i] = 0;
    }
}

/* Fill n bytes at dst from the DNAS random generator. */
static __inline__ void randfill(u8 *dst, u32 n) {
    u32 i;
    for (i = 0; i < n; i++) {
        dst[i] = (u32)((f32)func_003F6188() / 2147483520.0f * 256.0f);
    }
}

/* Open the library's sealed records at image one after the other, each checked by the tag it holds,
 * and store the value of the last one at out. Return zero, a reader's error or -0x27D9 when a tag is
 * wrong.
 * What is left: retail loads the address of record + 4 into $v0 and copies it to $s5 before the third
 * tag check; here it goes straight to $s5, so the call around it is scheduled differently. */
s32 func_003F1038(s32 unused, u8 *image, u32 *out) {
    s32 (*read_record)(u8 *, s32, u32 *, u8 *) = func_003F8070;
    s32 (*open_record)(u8 *, s32, u8 *, u8 *) = func_003F9498;
    u8 scratch[128];
    u8 key[32];
    u8 record[128];
    u32 value;
    u32 check;
    u32 check2;
    s32 ret;
    s32 first;
    s32 second;
    u32 i;

    func_003F61F0();
    DNAS_BEGIN(func_003F1038, 0, func_003F9208);
    ret = read_record(image + 0x300, 0x53, &value, record);
    if (ret != 0) {
        goto cleanup;
    }
    if (func_0011A2DC(record + 32, D_003CF1D0, 16) != 0) {
        ret = -0x27D9;
        goto cleanup;
    }
    copy(key, record, 32);
    randfill(record, 128);
    DNAS_END(func_003F1038, 0, func_003F9208);
    DNAS_BEGIN(func_003F1038, 1, func_003F9208);
    ret = open_record(key, 0x80, image + 0x500, record);
    if (ret != 0) {
        goto cleanup;
    }
    clear(key, 32);
    if (func_0011A2DC(record + 10, D_003CF1E8, 16) != 0) {
        ret = -0x27D9;
        goto cleanup;
    }
    first = record[5];
    second = record[4];
    randfill(record, 128);
    ret = read_record(image, first, &value, record);
    if (ret != 0) {
        goto cleanup;
    }
    DNAS_END(func_003F1038, 1, func_003F9208);
    DNAS_BEGIN(func_003F1038, 2, func_003F9208);
    if (func_0011A2DC(record + 4, D_003CF200, 16) != 0) {
        ret = -0x27D9;
        goto cleanup;
    }
    copy((u8 *)&value, record, 4);
    randfill(record, 128);
    if (value != 0x20005) {
        clear((u8 *)&value, 4);
        goto cleanup;
    }
    clear((u8 *)&value, 4);
    ret = read_record(image + 0x280, second, &value, record);
    if (ret != 0) {
        goto cleanup;
    }
    if (func_0011A2DC(record + 11, D_003CF218, 16) != 0) {
        ret = -0x27D9;
        goto cleanup;
    }
    copy((u8 *)&value, record + 4, 4);
    *out = value;
    randfill((u8 *)&check, 4);
    randfill((u8 *)&value, 4);
    randfill((u8 *)&check2, 4);
    DNAS_END(func_003F1038, 2, func_003F9208);
    ret = 0;
cleanup:
    DNAS_BEGIN(func_003F1038, 3, func_003F9208);
    for (i = 0; i < 128; i++) {
        scratch[i] = (u32)((f32)func_003F6188() / 2147483520.0f * 256.0f);
    }
    randfill(key, 32);
    func_003F6278(&value);
    func_003F6278(&value);
    func_003F6278(&value);
    DNAS_END(func_003F1038, 3, func_003F9208);
    return ret;
}
