/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004CCF68 (src/levels/39_multiplayer_menu/L39_004CCE58.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void func_L00_005336A0(s32, s32, s32, u32);

extern s32 D_00499E48;
extern u8 D_0049E558[];
extern u8 D_0049E560[];
extern u8 D_0049E570[];
extern u8 D_0049E648[];
extern u8 D_0049E658[];
extern s32 func_L00_0050FDA0(u8 *a0, u8 *out);
extern s32 func_L00_0050A550(u8 *);
extern s32 func_L00_0050A880(u8 *);
extern s32 func_L00_0050ADC0(u8 *);
extern s32 func_L00_0050B308(u8 *);
extern s32 func_L00_0050FEA8(u8 *, u8 *, u8 *);
extern s32 func_L00_0050CA78(void);
extern s32 func_L00_0050DA18(s32 a0, s32 a1, s32 a2, s32 a3);
extern s32 func_L00_0050DB28(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4);

/* Copy n bytes from the source to the destination. */
static __inline__ void copy(u8 *dst, u8 *src, u32 n) {
    s32 i;
    for (i = 0; i < n; i++) {
        dst[i] = src[i];
    }
}

/* Fill n bytes at dst from the DNAS random generator. */
static __inline__ void randfill(u8 *dst, u32 n) {
    s32 i;
    for (i = 0; i < n; i++) {
        dst[i] = (u32)((f32)func_L00_0050CA78() / 2147483520.0f * 256.0f);
    }
}

/* Collect device, version and title records for input into out. Return
 * the 256-byte report length or a negative status. */
s32 func_L00_00508D68(u8 *input, u8 *out) {
    u8 device_record[40];
    u8 extra_record[56];
    u8 version_record[32];
    u8 title_record[40];
    u8 key[16];
    u8 type;
    s32 ret;
    u32 i;
    u8 *p;
    s32 k;

    type = 0;
    DNAS_BEGIN(func_L00_00508D68, 0, func_L00_005336A0);
    if (D_00499E48 != 1) {
        ret = -8;
        goto cleanup;
    }
    if (func_L00_0050FDA0(input, &type) < 0) {
        ret = -0x193;
        goto cleanup;
    }
    if (type >= 2) {
        ret = -0x193;
        goto cleanup;
    }
    if (func_L00_0050A550(device_record) < 0) {
        ret = -0x191;
        goto cleanup;
    }
    if (func_L00_0050A880(extra_record) < 0) {
        ret = -0x191;
        goto cleanup;
    }
    if (type == 0) {
        if (func_L00_0050ADC0(version_record) < 0) {
            ret = -0x192;
            goto cleanup;
        }
        if (func_L00_0050B308(title_record) < 0) {
            ret = -0x192;
            goto cleanup;
        }
    }
    if (type == 1) {
        if (func_L00_0050FEA8(input, version_record, title_record) < 0) {
            ret = -0x193;
            goto cleanup;
        }
    }
    for (i = 0; i < 0x100; i++) {
        out[i] = 0;
    }
    copy(out, device_record, 40);
    p = out + 40;
    copy(p, extra_record, 56);
    p += 56;
    copy(p, title_record, 40);
    p += 40;
    copy(p, version_record, 32);
    p = out + 0xE8;
    for (k = 0; k < 16; k++) {
        p[k] = (u32)((f32)func_L00_0050CA78() / 2147483520.0f * 256.0f);
    }
    p += 16;
    {
        u8 *d = p;
        u8 *s = D_0049E558;
        s32 j;
        for (j = 0; j < 8; j++) {
            d[j] = s[j];
        }
    }
    if (func_L00_0050DB28((s32)out, (s32)(out + 0xE8), (s32)out, (s32)(out + 0xF0), 0x1D) < 0) {
        ret = -0x191;
        goto cleanup;
    }
    if (func_L00_0050DA18((s32)D_0049E648, (s32)D_0049E658, (s32)key, 2) < 0) {
        ret = -0x191;
        goto cleanup;
    }
    if (func_L00_0050DB28((s32)(out + 0xE8), (s32)key, (s32)(out + 0xE8), (s32)(key + 8), 2) < 0) {
        ret = -0x191;
        goto cleanup;
    }
    if (func_L00_0050DA18((s32)D_0049E560, (s32)D_0049E570, (s32)key, 2) < 0) {
        ret = -0x191;
        goto cleanup;
    }
    if (func_L00_0050DB28((s32)(out + 0xE8), (s32)key, (s32)(out + 0xE8), (s32)(key + 8), 3) < 0) {
        ret = -0x191;
        goto cleanup;
    }
    ret = 0x100;
cleanup:
    randfill(version_record, 32);
    randfill(device_record, 40);
    randfill(extra_record, 56);
    randfill(title_record, 40);
    randfill(key, 16);
    DNAS_END(func_L00_00508D68, 0, func_L00_005336A0);
    return ret;
}
