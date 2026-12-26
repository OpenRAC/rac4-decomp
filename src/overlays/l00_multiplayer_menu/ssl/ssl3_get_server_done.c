/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004C8088). */
s32 ssl3_get_server_done(void *a) {
    s32 out;
    long r;
    r = ssl3_get_message(a, 0x1160, 0x1161, 14, 30, &out);
    if (out == 0) {
        return r;
    }
    if (r > 0) {
        ssl3_send_alert(a, 2, 50);
        ERR_put_error(20, 145, 159, 0, 0);
    }
    return 1;
}
