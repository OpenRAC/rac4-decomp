/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004D8660 (src/levels/39_multiplayer_menu/L39_004D7740.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_menu_block_driver(s32, s32, s32, u32);

extern void libc_strncpy(void *, void *, s32);
extern s32 libc_strlen(void *);
extern void libc_strncat(void *, void *, s32);
extern long libc_strtol(void *, void *, s32);
extern s32 dnas_recv_match_text(u8 *, char *, s32, s32 *);
extern u8 *dnas_recv_skip_delimiters(u8 *, void *, s32 *);
extern s32 dnas_random_menu(void);
extern u8 dnas_http_digit_characters[];

/* Overwrite the temporary buffer with pseudorandom bytes. */
static __inline__ void wipe(void *buf, u32 n) {
    u8 *q = buf;
    u32 i;

    for (i = 0; i < n; i++) {
        q[i] = (u32)((f32)dnas_random_menu() / 2147483520.0f * 256.0f);
    }
}

/* Read the HTTP success line and headers into header. Set body_size
 * from Content-Length. Return header length or a negative status. */
s32 dnas_read_http_response_header(u8 *header, s32 *body_size) {
    char expected[0x100];
    s32 count = 0;
    char *cursor;
    char *part;
    u8 *end;
    s32 len;
    s32 n;
    s32 flag;

    DNAS_BEGIN(func_L00_00514460, 0, func_L00_004F9150);
    libc_strncpy(expected, DNAS_STRING("HTTP/1.0 200 OK\r\n"), 0x100);
    len = libc_strlen(expected);
    DNAS_END(func_L00_00514460, 0, func_L00_004F9150);
    n = dnas_recv_match_text(header, expected, 0, &count);
    if (n < 0) {
        return n;
    }
    if (n == 0) {
        return -0x6A;
    }
    if (n < len) {
        return -0x6A;
    }
    end = header + n;

    DNAS_BEGIN(func_L00_00514460, 1, func_L00_004F9150);
    libc_strncpy(expected, DNAS_STRING("Content-Length: "), 0x100);
    cursor = expected;
    len = libc_strlen(expected);
    DNAS_END(func_L00_00514460, 1, func_L00_004F9150);
    flag = 0;
    for (;;) {
        n = dnas_recv_match_text(end, cursor, flag, &count);
        if (n < 0) {
            return n;
        }
        if (n == len) {
            end += n;
            break;
        }
        flag = 1;
        if (n == 0) {
            flag = 0;
            end++;
        } else {
            end += n;
        }
    }
    cursor = (char *)dnas_recv_skip_delimiters(end, dnas_http_digit_characters, &count);
    n = libc_strtol(end, 0, 10);
    *body_size = n;
    if (n > 0x8033) {
        return -0x6A;
    }
    end = (u8 *)cursor;

    DNAS_BEGIN(func_L00_00514460, 2, func_L00_004F9150);
    part = DNAS_STRING("\r\n");
    libc_strncpy(expected, part, 0x100);
    libc_strncat(expected, part, libc_strlen(part));
    cursor = expected;
    len = libc_strlen(expected);
    DNAS_END(func_L00_00514460, 2, func_L00_004F9150);
    flag = 1;
    for (;;) {
        n = dnas_recv_match_text(end, cursor, flag, &count);
        if (n < 0) {
            return n;
        }
        if (n == len) {
            end += n;
            break;
        }
        flag = 1;
        if (n == 0) {
            flag = 0;
            end++;
        } else {
            end += n;
        }
    }
    wipe(expected, sizeof(expected));
    wipe(cursor, sizeof(cursor));
    return end - header;
}
