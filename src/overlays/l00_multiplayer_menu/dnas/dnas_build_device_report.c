/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004CCF68 (src/levels/39_multiplayer_menu/L39_004CCE58.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"
#include "names/level_00.h"
#include "names/levels.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_block_driver_mp_menu(s32, s32, s32, u32);

extern s32 dnas_report_initialized;
extern u8 D_0049E558[];
extern u8 D_0049E560[];
extern u8 D_0049E570[];
extern u8 D_0049E648[];
extern u8 D_0049E658[];
extern s32 dnas_input_type(u8 *a0, u8 *out);
extern s32 dnas_write_device_data_record(u8 *);
extern s32 dnas_write_empty_device_record(u8 *);
extern s32 dnas_make_version_record(u8 *);
extern s32 dnas_make_title_record(u8 *);
extern s32 dnas_recover_report_fields(u8 *, u8 *, u8 *);
extern s32 dnas_random_menu(void);
extern s32 dnas_des_encrypt(s32 a0, s32 a1, s32 a2, s32 a3);
extern s32 dnas_des_cbc_encrypt_menu(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4);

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
        dst[i] = (u32)((f32)dnas_random_menu() / 2147483520.0f * 256.0f);
    }
}

/* Collect device, version and title records for input into out. Return
 * the 256-byte report length or a negative status. */
s32 dnas_build_device_report(u8 *input, u8 *report) {
    u8 device_record[40];
    u8 extra_record[56];
    u8 version_record[32];
    u8 title_record[40];
    u8 key[16];
    u8 type;
    s32 status;
    u32 i;
    u8 *cursor;
    s32 k;

    type = 0;
    DNAS_BEGIN(func_L00_00508D68, 0, func_L00_005336A0);
    if (dnas_report_initialized != 1) {
        status = -8;
        goto cleanup;
    }
    if (dnas_input_type(input, &type) < 0) {
        status = -0x193;
        goto cleanup;
    }
    if (type >= 2) {
        status = -0x193;
        goto cleanup;
    }
    if (dnas_write_device_data_record(device_record) < 0) {
        status = -0x191;
        goto cleanup;
    }
    if (dnas_write_empty_device_record(extra_record) < 0) {
        status = -0x191;
        goto cleanup;
    }
    if (type == 0) {
        if (dnas_make_version_record(version_record) < 0) {
            status = -0x192;
            goto cleanup;
        }
        if (dnas_make_title_record(title_record) < 0) {
            status = -0x192;
            goto cleanup;
        }
    }
    if (type == 1) {
        if (dnas_recover_report_fields(input, version_record, title_record) < 0) {
            status = -0x193;
            goto cleanup;
        }
    }
    for (i = 0; i < 0x100; i++) {
        report[i] = 0;
    }
    copy(report, device_record, 40);
    cursor = report + 40;
    copy(cursor, extra_record, 56);
    cursor += 56;
    copy(cursor, title_record, 40);
    cursor += 40;
    copy(cursor, version_record, 32);
    cursor = report + 0xE8;
    for (k = 0; k < 16; k++) {
        cursor[k] = (u32)((f32)dnas_random_menu() / 2147483520.0f * 256.0f);
    }
    cursor += 16;
    {
        u8 *d = cursor;
        u8 *s = D_0049E558;
        s32 j;
        for (j = 0; j < 8; j++) {
            d[j] = s[j];
        }
    }
    if (dnas_des_cbc_encrypt_menu((s32)report, (s32)(report + 0xE8), (s32)report, (s32)(report + 0xF0), 0x1D) < 0) {
        status = -0x191;
        goto cleanup;
    }
    if (dnas_des_encrypt((s32)D_0049E648, (s32)D_0049E658, (s32)key, 2) < 0) {
        status = -0x191;
        goto cleanup;
    }
    if (dnas_des_cbc_encrypt_menu((s32)(report + 0xE8), (s32)key, (s32)(report + 0xE8), (s32)(key + 8), 2) < 0) {
        status = -0x191;
        goto cleanup;
    }
    if (dnas_des_encrypt((s32)D_0049E560, (s32)D_0049E570, (s32)key, 2) < 0) {
        status = -0x191;
        goto cleanup;
    }
    if (dnas_des_cbc_encrypt_menu((s32)(report + 0xE8), (s32)key, (s32)(report + 0xE8), (s32)(key + 8), 3) < 0) {
        status = -0x191;
        goto cleanup;
    }
    status = 0x100;
cleanup:
    randfill(version_record, 32);
    randfill(device_record, 40);
    randfill(extra_record, 56);
    randfill(title_record, 40);
    randfill(key, 16);
    DNAS_END(func_L00_00508D68, 0, func_L00_005336A0);
    return status;
}
