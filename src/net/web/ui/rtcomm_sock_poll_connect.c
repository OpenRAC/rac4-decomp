/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 rt_socket_update(void);
extern s32 rt_socket_ready(void *o, s32 *out);
extern void web_set_error(s32 a0);
extern void assert_fail(char *arg0, s32 arg1);
extern char str_rtcomm_sock_cpp[];

/* Check a state pair and report an error when it is inconsistent. */
s32 rtcomm_sock_poll_connect(u8 *a0) {
    s32 out;
    s32 r;
    s32 k;

    if (rt_socket_update() == 0) {
        r = rt_socket_ready(*(void **)(a0 + 0xC), &out);
        k = out;
        if (k == 1 && r == 0) {
            return 1;
        }
        if (k != 0 || r != 0) {
            if (r != 0) {
                web_set_error(0x26);
            } else {
                web_set_error(0x26);
                assert_fail(str_rtcomm_sock_cpp, 0x1CA);
            }
        }
    }
    return 0;
}
