/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 methods;
    s32 state;
} HttpConnectionHeader;

extern s32 http_connection_get_state(void *arg0);
extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern void assert_fail(char *arg0, s32 arg1);
extern char str_chttp_cpp[];
extern s8 str_state_http_idle_on_enter[];
extern s8 str_state_http_idle_on_update[];
extern s8 str_state_http_get_host_by_name[];
extern s8 str_state_http_get_host_by_name_2[];
extern s8 str_state_http_connect_wait_on_enter[];
extern s8 str_state_http_connect_wait_on_update[];
extern s8 str_state_http_send_on_enter[];
extern s8 str_state_http_send_on_update[];
extern s8 str_state_http_recv_on_enter[];
extern s8 str_state_http_recv_on_update[];
extern s8 str_state_http_notset[];
extern s8 str_state_http_secure_connecting_on_enter[];
extern s8 str_state_http_secure_connecting_on_update[];
extern s8 str_state_http_secure_connecting_on_update_2[];
extern s8 str_max_state_http_secure[];
extern s8 str_default[];
extern s8 str_state_http_idle_on_enter_2[];
extern s8 str_state_http_idle_on_update_2[];
extern s8 str_state_http_get_host_by_name_3[];
extern s8 str_state_http_get_host_by_name_4[];
extern s8 str_state_http_connect_wait_on_enter_2[];
extern s8 str_state_http_connect_wait_on_update_2[];
extern s8 str_state_http_send_on_enter_2[];
extern s8 str_state_http_send_on_update_2[];
extern s8 str_state_http_recv_on_enter_2[];
extern s8 str_state_http_recv_on_update_2[];
extern s8 str_state_http_notset_2[];
extern s8 str_state_http_secure_connecting_on_enter_2[];
extern s8 str_state_http_secure_connecting_on_update_3[];
extern s8 str_state_http_secure_connecting_on_update_4[];
extern s8 str_max_state_http_secure_2[];
extern s8 str_default_2[];

/* Formats "OLD --> NEW" state names around setting the state at +4 to arg1; asserts if the text would overflow. */
void http_connection_set_state(HttpConnectionHeader *arg0, s32 arg1) {
    s8 from[0x40];
    s8 to[0x40];
    s32 len;

    switch (http_connection_get_state(arg0)) {
    case 1:
        len = libc_sprintf(from, str_state_http_idle_on_enter);
        break;
    case 2:
        len = libc_sprintf(from, str_state_http_idle_on_update);
        break;
    case 3:
        len = libc_sprintf(from, str_state_http_get_host_by_name);
        break;
    case 4:
        len = libc_sprintf(from, str_state_http_get_host_by_name_2);
        break;
    case 5:
        len = libc_sprintf(from, str_state_http_connect_wait_on_enter);
        break;
    case 6:
        len = libc_sprintf(from, str_state_http_connect_wait_on_update);
        break;
    case 10:
        len = libc_sprintf(from, str_state_http_send_on_enter);
        break;
    case 11:
        len = libc_sprintf(from, str_state_http_send_on_update);
        break;
    case 12:
        len = libc_sprintf(from, str_state_http_recv_on_enter);
        break;
    case 13:
        len = libc_sprintf(from, str_state_http_recv_on_update);
        break;
    case 0:
        len = libc_sprintf(from, str_state_http_notset);
        break;
    case 7:
        len = libc_sprintf(from, str_state_http_secure_connecting_on_enter);
        break;
    case 8:
        len = libc_sprintf(from, str_state_http_secure_connecting_on_update);
        break;
    case 9:
        len = libc_sprintf(from, str_state_http_secure_connecting_on_update_2);
        break;
    case 0x7FFFFFFF:
        len = libc_sprintf(from, str_max_state_http_secure);
        break;
    default:
        len = libc_sprintf(from, str_default);
        break;
    }
    arg0->state = arg1;
    switch (http_connection_get_state(arg0)) {
    case 1:
        len += libc_sprintf(to, str_state_http_idle_on_enter_2);
        break;
    case 2:
        len += libc_sprintf(to, str_state_http_idle_on_update_2);
        break;
    case 3:
        len += libc_sprintf(to, str_state_http_get_host_by_name_3);
        break;
    case 4:
        len += libc_sprintf(to, str_state_http_get_host_by_name_4);
        break;
    case 5:
        len += libc_sprintf(to, str_state_http_connect_wait_on_enter_2);
        break;
    case 6:
        len += libc_sprintf(to, str_state_http_connect_wait_on_update_2);
        break;
    case 10:
        len += libc_sprintf(to, str_state_http_send_on_enter_2);
        break;
    case 11:
        len += libc_sprintf(to, str_state_http_send_on_update_2);
        break;
    case 12:
        len += libc_sprintf(to, str_state_http_recv_on_enter_2);
        break;
    case 13:
        len += libc_sprintf(to, str_state_http_recv_on_update_2);
        break;
    case 0:
        len += libc_sprintf(to, str_state_http_notset_2);
        break;
    case 7:
        len += libc_sprintf(to, str_state_http_secure_connecting_on_enter_2);
        break;
    case 8:
        len += libc_sprintf(to, str_state_http_secure_connecting_on_update_3);
        break;
    case 9:
        len += libc_sprintf(to, str_state_http_secure_connecting_on_update_4);
        break;
    case 0x7FFFFFFF:
        len += libc_sprintf(to, str_max_state_http_secure_2);
        break;
    default:
        len += libc_sprintf(to, str_default_2);
        break;
    }
    if (len >= 0x80) {
        assert_fail(str_chttp_cpp, 0x625);
    }
}
