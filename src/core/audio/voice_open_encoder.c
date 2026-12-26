/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 libc_printf(const char *fmt, ...);
extern s32 voice_check_license_expiry(s32 arg0);
extern s32 voice_create_analysis(void *arg0, s32 arg1);
extern s32 voice_close_encoder(u8 **arg0);
extern s32 *(*voice_alloc[])(s32, s32);
extern u16 voice_instance_count[];
extern s32 voice_vu_mode[];
extern char str_evaluation_period_has_expired_exiting[];
extern char str_clock_incorrectly_set_please_adjust_to[];

/* Allocates a 0x38-byte encoder handle, its VU buffers and analysis state and counts it; returns
   0 or an error code. */
s32 voice_open_encoder(u8 **out) {
    s32 temp;
    s32 t;
    s32 a1;
    u8 *encoder;

    if (out == 0) {
        return 0x181A;
    }
    *out = 0;
    temp = voice_check_license_expiry(0);
    if (temp == 1) {
        libc_printf(str_evaluation_period_has_expired_exiting);
        return 0x1965;
    }
    if (temp == -1) {
        libc_printf(str_clock_incorrectly_set_please_adjust_to);
        return 0x1965;
    }
    encoder = (u8 *)voice_alloc[0](1, 0x38);
    if (encoder == 0) {
        goto block_14;
    }
    *out = encoder;
    encoder[0x18] = 0xA;
    *(s64 *)encoder = 0xFACE;
    *(s64 *)(encoder + 0x8) = 0x64;
    *(s64 *)(encoder + 0x10) = 0xBB8;
    if (voice_vu_mode[0] != 3) {
        a1 = *(s32 *)(encoder + 0x24);
    } else {
        t = (s32)voice_alloc[0](0x1000, 1);
        *(s32 *)(encoder + 0x30) = t;
        if (t == 0) {
            goto block_14;
        }
        t = (s32)voice_alloc[0](0x1000, 1);
        *(s32 *)(encoder + 0x34) = t;
        if (t == 0) {
            goto block_14;
        }
        a1 = *(s32 *)(encoder + 0x24);
    }
    if (voice_create_analysis(encoder + 0x1C, a1) == 0) {
        voice_instance_count[0] += 1;
        return 0;
    }
    voice_close_encoder(out);
block_14:
    return 0x1770;
}
