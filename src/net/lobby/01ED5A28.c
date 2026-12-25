/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern s32 libc_memset(void *, s32, s32);
extern s32 libc_printf(const char *fmt, ...);
extern s32 net_resend_request_1_15(void *);
extern u8 D_001983A0[];
extern u8 D_1B78E0[];
extern s32 D_1BC84C;
extern void (*D_1BCA44)(void *, s32);

/* Callback for the queued path of `net_send_request_1_15`: sends the saved request; when that fails, calls
   the registered callback with a zeroed reply. */
void func_01ED5A28(void) {
    u8 reply[0x1C];

    libc_printf((const char *)D_001983A0);
    if (net_resend_request_1_15(D_1B78E0) != 0) {
        libc_memset(reply, 0, 0x1C);
        *(s32 *)(reply + 0x18) = 0;
        if (D_1BCA44 != 0) {
            D_1BCA44(reply, D_1BC84C);
        }
    }
}
