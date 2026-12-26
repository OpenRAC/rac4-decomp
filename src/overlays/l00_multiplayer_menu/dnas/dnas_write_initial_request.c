/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 dnas_write_version(void *arg0);
extern s32 dnas_write_request_identifier(void *arg0);
extern s32 dnas_read_challenge_leading_byte();
extern s32 dnas_build_device_report(u8 *arg0, u8 *arg1);
extern s32 dnas_write_optional_field(void *arg0);
extern s32 dnas_write_empty_id(void *arg0);
extern s32 dnas_get_device_mode();
extern u8 dnas_challenge_data_buffer[];
extern s32 D_00498C68[];

// Writes several sections to the output buffer and returns the length or an error.
s32 dnas_write_initial_request(u8 *arg0) {
    u8 *p;
    u8 *src;
    u8 *base;
    u32 i;
    s32 n;
    char empty[1];

    p = arg0 + dnas_write_version(arg0);
    p += dnas_write_request_identifier(p);
    base = dnas_challenge_data_buffer;
    src = base + 0x10000;
    n = dnas_build_device_report(base, src);
    if (n < 0) {
        return n;
    }

    for (i = 0; i < 0x100; i++) {
        p[i] = src[i];
    }
    p += n;

    n = dnas_get_device_mode();
    if (n < 0) {
        empty[0] = 0;
        return dnas_read_challenge_leading_byte(empty);
    }

    if (n > 0 && (D_00498C68[0] & 1) == 0) {
        n = dnas_write_optional_field(p);
        if (n < 0) {
            return n;
        }
        p += n;
        n = dnas_write_empty_id(p);
        if (n < 0) {
            return n;
        }
        p += n;
    }
    return p - arg0;
}
