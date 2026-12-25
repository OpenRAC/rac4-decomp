/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct {
    s32 f0;
    s32 f4;
} Type1;

extern s32 http_connection_get_state(void *arg0);
extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern void assert_fail(char *arg0, s32 arg1);
extern char D_0019B870[];
extern s8 D_0019BB18[];
extern s8 D_0019BB38[];
extern s8 D_0019BB58[];
extern s8 D_0019BB88[];
extern s8 D_0019BBB8[];
extern s8 D_0019BBE0[];
extern s8 D_0019BC08[];
extern s8 D_0019BC28[];
extern s8 D_0019BC48[];
extern s8 D_0019BC68[];
extern s8 D_0019BC88[];
extern s8 D_0019BCA0[];
extern s8 D_0019BCD0[];
extern s8 D_0019BD00[];
extern s8 D_0019BD30[];
extern s8 D_0019BD50[];
extern s8 D_0019BD60[];
extern s8 D_0019BD80[];
extern s8 D_0019BDA0[];
extern s8 D_0019BDC8[];
extern s8 D_0019BDF0[];
extern s8 D_0019BE18[];
extern s8 D_0019BE40[];
extern s8 D_0019BE60[];
extern s8 D_0019BE80[];
extern s8 D_0019BEA0[];
extern s8 D_0019BEC0[];
extern s8 D_0019BED8[];
extern s8 D_0019BF00[];
extern s8 D_0019BF30[];
extern s8 D_0019BF60[];
extern s8 D_0019BF78[];

/* Formats "OLD --> NEW" state names around setting the state at +4 to arg1; asserts if the text would overflow. */
void func_01EEBEA4(Type1 *arg0, s32 arg1) {
    s8 from[0x40];
    s8 to[0x40];
    s32 len;

    switch (http_connection_get_state(arg0)) {
    case 1:
        len = libc_sprintf(from, D_0019BB18);
        break;
    case 2:
        len = libc_sprintf(from, D_0019BB38);
        break;
    case 3:
        len = libc_sprintf(from, D_0019BB58);
        break;
    case 4:
        len = libc_sprintf(from, D_0019BB88);
        break;
    case 5:
        len = libc_sprintf(from, D_0019BBB8);
        break;
    case 6:
        len = libc_sprintf(from, D_0019BBE0);
        break;
    case 10:
        len = libc_sprintf(from, D_0019BC08);
        break;
    case 11:
        len = libc_sprintf(from, D_0019BC28);
        break;
    case 12:
        len = libc_sprintf(from, D_0019BC48);
        break;
    case 13:
        len = libc_sprintf(from, D_0019BC68);
        break;
    case 0:
        len = libc_sprintf(from, D_0019BC88);
        break;
    case 7:
        len = libc_sprintf(from, D_0019BCA0);
        break;
    case 8:
        len = libc_sprintf(from, D_0019BCD0);
        break;
    case 9:
        len = libc_sprintf(from, D_0019BD00);
        break;
    case 0x7FFFFFFF:
        len = libc_sprintf(from, D_0019BD30);
        break;
    default:
        len = libc_sprintf(from, D_0019BD50);
        break;
    }
    arg0->f4 = arg1;
    switch (http_connection_get_state(arg0)) {
    case 1:
        len += libc_sprintf(to, D_0019BD60);
        break;
    case 2:
        len += libc_sprintf(to, D_0019BD80);
        break;
    case 3:
        len += libc_sprintf(to, D_0019BDA0);
        break;
    case 4:
        len += libc_sprintf(to, D_0019BDC8);
        break;
    case 5:
        len += libc_sprintf(to, D_0019BDF0);
        break;
    case 6:
        len += libc_sprintf(to, D_0019BE18);
        break;
    case 10:
        len += libc_sprintf(to, D_0019BE40);
        break;
    case 11:
        len += libc_sprintf(to, D_0019BE60);
        break;
    case 12:
        len += libc_sprintf(to, D_0019BE80);
        break;
    case 13:
        len += libc_sprintf(to, D_0019BEA0);
        break;
    case 0:
        len += libc_sprintf(to, D_0019BEC0);
        break;
    case 7:
        len += libc_sprintf(to, D_0019BED8);
        break;
    case 8:
        len += libc_sprintf(to, D_0019BF00);
        break;
    case 9:
        len += libc_sprintf(to, D_0019BF30);
        break;
    case 0x7FFFFFFF:
        len += libc_sprintf(to, D_0019BF60);
        break;
    default:
        len += libc_sprintf(to, D_0019BF78);
        break;
    }
    if (len >= 0x80) {
        assert_fail(D_0019B870, 0x625);
    }
}
