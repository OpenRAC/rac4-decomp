/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 dnas_socket_l00;
extern s32 dnas_ssl_enabled_l00;
extern s32 dnas_ssl_l00;
extern s32 dnas_arm_timeout(void);
extern void dnas_cancel_timeout(void);
extern s32 SSL_write(s32 connection, void *buffer, s32 length);
extern s32 *net_errno_ptr_forward(void);
extern s32 dnas_socket_error(s32 error);
extern s64 net_socket_send_call_mp(s32 handle, const void *data, u32 count, u32 flags);

/* Translate the status and release the temporary handle if one was acquired. */
s32 dnas_transport_send(void *buffer, s32 length)
{
    s32 handle;
    s32 result;

    handle = dnas_arm_timeout();
    if (dnas_ssl_enabled_l00) {
        result = SSL_write(dnas_ssl_l00, buffer, length);
        if (result < 0) {
            if (*net_errno_ptr_forward() == 0x71) {
                result = dnas_socket_error(*net_errno_ptr_forward());
            } else {
                result = -0x262;
            }
        }
    } else {
        result = net_socket_send_call_mp(dnas_socket_l00, buffer, length, 0);
        if (result < 0) {
            result = dnas_socket_error(*net_errno_ptr_forward());
        }
    }
    if (handle >= 0) {
        dnas_cancel_timeout();
    }
    return result;
}
