/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"

typedef struct {
    s32 f0;
    s32 f4;
} Type1;

extern s32 http_connection_get_state(void *arg0);
extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern void assert_fail(char *arg0, s32 arg1);
extern char D_0019B8F0[];
extern s8 D_0019BB98[];
extern s8 D_0019BBB8[];
extern s8 D_0019BBD8[];
extern s8 D_0019BC08[];
extern s8 D_0019BC38[];
extern s8 D_0019BC60[];
extern s8 D_0019BC88[];
extern s8 D_0019BCA8[];
extern s8 D_0019BCC8[];
extern s8 D_0019BCE8[];
extern s8 D_0019BD08[];
extern s8 D_0019BD20[];
extern s8 D_0019BD50[];
extern s8 D_0019BD80[];
extern s8 D_0019BDB0[];
extern s8 D_0019BDD0[];
extern s8 D_0019BDE0[];
extern s8 D_0019BE00[];
extern s8 D_0019BE20[];
extern s8 D_0019BE48[];
extern s8 D_0019BE70[];
extern s8 D_0019BE98[];
extern s8 D_0019BEC0[];
extern s8 D_0019BEE0[];
extern s8 D_0019BF00[];
extern s8 D_0019BF20[];
extern s8 D_0019BF40[];
extern s8 D_0019BF58[];
extern s8 D_0019BF80[];
extern s8 D_0019BFB0[];
extern s8 D_0019BFE0[];
extern s8 D_0019BFF8[];

/* Formats "OLD --> NEW" state names around setting the state at +4 to arg1; asserts if the text would overflow. */
void func_01EEBEA4__pal(Type1 *arg0, s32 arg1) {
    s8 from[0x40];
    s8 to[0x40];
    s32 len;

    switch (http_connection_get_state(arg0)) {
    case 1:
        len = libc_sprintf(from, D_0019BB98);
        break;
    case 2:
        len = libc_sprintf(from, D_0019BBB8);
        break;
    case 3:
        len = libc_sprintf(from, D_0019BBD8);
        break;
    case 4:
        len = libc_sprintf(from, D_0019BC08);
        break;
    case 5:
        len = libc_sprintf(from, D_0019BC38);
        break;
    case 6:
        len = libc_sprintf(from, D_0019BC60);
        break;
    case 10:
        len = libc_sprintf(from, D_0019BC88);
        break;
    case 11:
        len = libc_sprintf(from, D_0019BCA8);
        break;
    case 12:
        len = libc_sprintf(from, D_0019BCC8);
        break;
    case 13:
        len = libc_sprintf(from, D_0019BCE8);
        break;
    case 0:
        len = libc_sprintf(from, D_0019BD08);
        break;
    case 7:
        len = libc_sprintf(from, D_0019BD20);
        break;
    case 8:
        len = libc_sprintf(from, D_0019BD50);
        break;
    case 9:
        len = libc_sprintf(from, D_0019BD80);
        break;
    case 0x7FFFFFFF:
        len = libc_sprintf(from, D_0019BDB0);
        break;
    default:
        len = libc_sprintf(from, D_0019BDD0);
        break;
    }
    arg0->f4 = arg1;
    switch (http_connection_get_state(arg0)) {
    case 1:
        len += libc_sprintf(to, D_0019BDE0);
        break;
    case 2:
        len += libc_sprintf(to, D_0019BE00);
        break;
    case 3:
        len += libc_sprintf(to, D_0019BE20);
        break;
    case 4:
        len += libc_sprintf(to, D_0019BE48);
        break;
    case 5:
        len += libc_sprintf(to, D_0019BE70);
        break;
    case 6:
        len += libc_sprintf(to, D_0019BE98);
        break;
    case 10:
        len += libc_sprintf(to, D_0019BEC0);
        break;
    case 11:
        len += libc_sprintf(to, D_0019BEE0);
        break;
    case 12:
        len += libc_sprintf(to, D_0019BF00);
        break;
    case 13:
        len += libc_sprintf(to, D_0019BF20);
        break;
    case 0:
        len += libc_sprintf(to, D_0019BF40);
        break;
    case 7:
        len += libc_sprintf(to, D_0019BF58);
        break;
    case 8:
        len += libc_sprintf(to, D_0019BF80);
        break;
    case 9:
        len += libc_sprintf(to, D_0019BFB0);
        break;
    case 0x7FFFFFFF:
        len += libc_sprintf(to, D_0019BFE0);
        break;
    default:
        len += libc_sprintf(to, D_0019BFF8);
        break;
    }
    if (len >= 0x80) {
        assert_fail(D_0019B8F0, 0x625);
    }
}
