/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern char D_001981E8[];
extern char D_00198208[];
extern char D_00198218[];
extern char D_00198238[];
extern char D_00198250[];
extern char D_00198268[];
extern char D_00198280[];
extern char D_00198298[];
extern char D_001982A8[];
extern char D_001982C0[];
extern char D_001982E0[];
extern char D_00198300[];
extern char D_00198320[];
extern char D_00198340[];
extern char D_00198358[];
extern u8 D_001B7878[];
extern void (*D_001BCA40)(void *, s32);
extern s32 D_001BC848;

extern s32 libc_printf(const char *, ...);
extern void func_01ED4380(char *, s32);
extern void func_01ED43E8(char *, s32);
extern s32 net_resend_request_1_07(void *);
extern s32 libc_memset(void *, s32, s32);

/* Callback for the queued path of `net_send_request_1_07`: logs the result status, resends the saved
   request on status 2 or 3, and otherwise (or when the resend fails) calls the registered
   callback with a zeroed reply holding a negative error code at +0x18. */
void func_01ED5860(void *arg0, s32 *status) {
    char buf[0x40];
    u8 reply[0xC4];
    s32 error_code = -0x3E3;
    s32 resend;

    (void)arg0;
    libc_printf(D_001981E8);
    func_01ED4380(buf, 0x40);
    libc_printf(D_00198208, buf);
    func_01ED43E8(buf, 0x40);
    libc_printf(D_00198208, buf);
    libc_printf(D_00198218, *status);

    switch (*status) {
    case 0:
        libc_printf(D_00198238);
        resend = 0;
        break;
    case 1:
        libc_printf(D_00198250);
        resend = 0;
        break;
    case 2:
        libc_printf(D_00198268);
        resend = 1;
        break;
    case 3:
        libc_printf(D_00198280);
        resend = 1;
        break;
    case 4:
        error_code = -0x3E5;
        libc_printf(D_00198298);
        resend = 0;
        break;
    case 5:
        error_code = -0x3BA;
        libc_printf(D_001982A8);
        resend = 0;
        break;
    case 6:
        error_code = -0x3E6;
        libc_printf(D_001982C0);
        resend = 0;
        break;
    case 7:
        error_code = -0x3D2;
        libc_printf(D_001982E0);
        resend = 0;
        break;
    case 8:
        libc_printf(D_00198300);
        resend = 0;
        break;
    case 9:
        libc_printf(D_00198320);
        resend = 0;
        break;
    case 10:
        libc_printf(D_00198340);
        resend = 0;
        break;
    default:
        libc_printf(D_00198358);
        resend = 0;
        break;
    }

    if (!resend || net_resend_request_1_07(D_001B7878) != 0) {
        libc_memset(reply, 0, 0xC4);
        *(s32 *)(reply + 0x18) = error_code;
        if (D_001BCA40 != 0) {
            D_001BCA40(reply, D_001BC848);
        }
    }
}
