/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 dnas_arm_timeout(void);
extern void dnas_cancel_timeout(void);
extern s32 dnas_ssl_read(s32, s32, s32);
extern s32 dnas_socket_read(s32, s32, s32);

extern s32 dnas_socket[];
extern s32 dnas_ssl_enabled[];
extern s32 dnas_ssl[];

/* Reads from the SSL connection or the plain socket, as configured, under a timeout. Returns the
   read result. */
s32 dnas_transport_read(s32 buffer, s32 length) {
    s32 timer;
    s32 result;

    timer = dnas_arm_timeout();
    if (dnas_ssl_enabled[0] != 0) {
        result = dnas_ssl_read(dnas_ssl[0], buffer, length);
    } else {
        result = dnas_socket_read(dnas_socket[0], buffer, length);
    }
    if (timer >= 0) {
        dnas_cancel_timeout();
    }
    return result;
}
