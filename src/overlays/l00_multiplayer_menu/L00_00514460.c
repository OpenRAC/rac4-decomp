/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004D8660 (src/levels/39_multiplayer_menu/L39_004D7740.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void func_L00_004F9150(s32, s32, s32, u32);

extern void func_0011AFC8(void *, void *, s32);
extern s32 func_0011AB04(void *);
extern void func_0011AC48(void *, void *, s32);
extern long func_00126718(void *, void *, s32);
extern s32 func_L00_00513F68(u8 *, char *, s32, s32 *);
extern u8 *func_L00_005141E0(u8 *, void *, s32 *);
extern s32 func_L00_0050CA78(void);
extern u8 D_004AD0D0[];

/* Overwrite the temporary buffer with pseudorandom bytes. */
static __inline__ void wipe(void *buf, u32 n) {
    u8 *q = buf;
    u32 i;

    for (i = 0; i < n; i++) {
        q[i] = (u32)((f32)func_L00_0050CA78() / 2147483520.0f * 256.0f);
    }
}

/* Read the HTTP success line and headers into header. Set body_size
 * from Content-Length. Return header length or a negative status. */
s32 func_L00_00514460(u8 *header, s32 *body_size) {
    char expected[0x100];
    s32 count = 0;
    char *cursor;
    char *part;
    u8 *end;
    s32 len;
    s32 n;
    s32 flag;

    DNAS_BEGIN(func_L00_00514460, 0, func_L00_004F9150);
    func_0011AFC8(expected, DNAS_STRING("HTTP/1.0 200 OK\r\n"), 0x100);
    len = func_0011AB04(expected);
    DNAS_END(func_L00_00514460, 0, func_L00_004F9150);
    n = func_L00_00513F68(header, expected, 0, &count);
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
    func_0011AFC8(expected, DNAS_STRING("Content-Length: "), 0x100);
    cursor = expected;
    len = func_0011AB04(expected);
    DNAS_END(func_L00_00514460, 1, func_L00_004F9150);
    flag = 0;
    for (;;) {
        n = func_L00_00513F68(end, cursor, flag, &count);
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
    cursor = (char *)func_L00_005141E0(end, D_004AD0D0, &count);
    n = func_00126718(end, 0, 10);
    *body_size = n;
    if (n > 0x8033) {
        return -0x6A;
    }
    end = (u8 *)cursor;

    DNAS_BEGIN(func_L00_00514460, 2, func_L00_004F9150);
    part = DNAS_STRING("\r\n");
    func_0011AFC8(expected, part, 0x100);
    func_0011AC48(expected, part, func_0011AB04(part));
    cursor = expected;
    len = func_0011AB04(expected);
    DNAS_END(func_L00_00514460, 2, func_L00_004F9150);
    flag = 1;
    for (;;) {
        n = func_L00_00513F68(end, cursor, flag, &count);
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
