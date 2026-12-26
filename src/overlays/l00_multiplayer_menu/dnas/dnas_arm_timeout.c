/* cflags: @ee296 @eeas -O2 -G0 -fno-strict-aliasing */
/* Ported from rac3-decomp's src/levels/39_multiplayer_menu/L39_004B5950.c (GPL-3.0), the same code in both games. One file, because the compiler
 * knows of the functions above in the same file that they do not throw, and that changes the branches
 * after calls to them. */
#include "common.h"
#include "dnas.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_menu_block_driver(s32, s32, s32, u32);

typedef struct DnasTimeoutState {
    u8 pad0[0x410];
    long timeout_ticks;
    u8 pad418[0x106F8 - 0x418];
    s32 timeout_disabled;
} DnasTimeoutState;
typedef struct DnasAlarm {
    s32 id;
    s32 pad[3];
} DnasAlarm;
typedef struct {
    u8 sin_len;
    u8 sin_family;
    u16 sin_port;
    u8 sin_addr[4];
    u8 sin_zero[8];
} DnasSocketAddress;
typedef struct {
    char *h_name;
    char **h_aliases;
    s32 h_addrtype;
    u32 h_length;
    char **h_addr_list;
} DnasHostEntry;
typedef struct {
    u8 pad0[0x204];
    char host[0x200];
    s32 proxy;
    u16 port;
} DnasTransportConnectView;

extern DnasTimeoutState dnas_session;
extern DnasAlarm dnas_timeout_alarm_id;
extern void dnas_timeout_alarm(void);
extern s32 set_alarm(long, void *, s32);
extern s32 alarm_cancel(s32);
extern s32 signal_sema(s32);
extern s32 dnas_socket;
extern s32 dnas_resolver_semaphore;
extern void poll_sema(s32);
extern u16 byte_swap_u16_wrapper_mp(u16);
extern s32 inet_aton_forward(char *, void *);
extern DnasHostEntry *gethostbyname_forward(char *);
extern s32 *net_h_errno_ptr_forward(void);
extern s32 dnas_resolver_error(s32);
extern s32 *net_errno_ptr_forward(void);
extern s32 dnas_socket_error(s32);
extern s32 net_socket_close_mp(s32, s32);
extern s32 net_socket_create_forward(s32, s32, s32);
extern s32 func_L00_005663B0(s32, void *, s32);
extern void libc_strncpy(void *, void *, s32);
extern void libc_strncat(void *, void *, s32);
extern s32 ksnprintf(char *, s32, char *, ...);
extern s32 libc_strlen(char *);
extern long net_socket_send_call_mp(s32, u8 *, s32, s32);
extern s32 dnas_read_http_status(s32);
extern s32 SSL_CTX_ctrl(void *, s32, s32, s32);
extern void *ssl_connection_new(void *);
extern void ssl_set_info_callback(void *, void *);
extern void ssl_set_message_callback(void *, void *, s32);
extern void ssl_set_connect_state(void *);
extern void *bio_wrap_socket(s32, s32);
extern void bio_set_callback(void *, void *);
extern void SSL_set_bio(void *, void *, void *);
extern s32 ssl_do_handshake(void *);
extern s32 SSL_get_error(void *, s32);
extern s32 dnas_transport_close(void);
extern s32 dnas_random_menu(void);
extern void dnas_trace_handshake(void *);
extern s32 dnas_trace_alert();
extern long dnas_trace_io_data(void *, s32, u8 *, s32, long, long);
extern s32 dnas_connection_open;
extern s32 dnas_ssl_enabled;
extern void *dnas_ssl_ctx;
extern void *dnas_ssl;
extern char dnas_server_host[];
extern u16 dnas_server_port;
extern char dnas_http_request_buffer[];
extern char D_004ABA98[];

/* Schedule the connection timeout if enabled and idle. Return the alarm ID or
 * -1 when skipped. */
s32 dnas_arm_timeout(void) {
    DnasTimeoutState *session = &dnas_session;
    DnasAlarm *alarm;

    if (session->timeout_ticks != 0) {
        alarm = &dnas_timeout_alarm_id;
        if (alarm->id < 0 && session->timeout_disabled == 0) {
            return alarm->id = set_alarm(session->timeout_ticks, dnas_timeout_alarm, 0);
        }
    }
    return -1;
}

/* Cancel the active timeout and mark its ID unused. */
void dnas_cancel_timeout(void) {
    DnasAlarm *alarm = &dnas_timeout_alarm_id;
    s32 alarm_id = alarm->id;
    if (alarm_id >= 0) {
        alarm_cancel(alarm_id);
        alarm->id = -1;
    }
}

/* Zero n bytes starting at p. */
static __inline__ void bzero(void *p, u32 n) {
    u8 *c = p;
    u32 k;
    for (k = 0; k < n; k++) {
        c[k] = 0;
    }
}

/* Copy n bytes from the source to the destination. */
static __inline__ void bcopy(void *src, void *dst, u32 n) {
    u8 *s = src;
    u8 *d = dst;
    u32 k;
    for (k = 0; k < n; k++) {
        d[k] = s[k];
    }
}

/* Connect to host on port, trying resolved IPv4 addresses in order. Return
 * zero with a live socket or a negative DNAS error. (First ported by hdglifezach,
 * openrac-deadlocked 2c4b3138.) */
s32 dnas_connect_host(char *host, u16 port) {
    DnasSocketAddress address;
    DnasHostEntry *entry;
    s32 numeric;
    s32 address_index;
    s32 ret;
    s32 stop;

    entry = 0;
    stop = 0;
    bzero(&address, 16);
    address.sin_family = 2;
    address.sin_port = byte_swap_u16_wrapper_mp(port);
    numeric = inet_aton_forward(host, address.sin_addr);
    address_index = 0;
    if (!numeric) {
        signal_sema(dnas_resolver_semaphore);
        entry = gethostbyname_forward(host);
        poll_sema(dnas_resolver_semaphore);
        if (entry == 0) {
            ret = dnas_resolver_error(*net_h_errno_ptr_forward());
            goto out;
        }
        if (entry->h_length > 4) {
            ret = -0x267;
            goto out;
        }
        bcopy(entry->h_addr_list[0], address.sin_addr, 4);
        address_index = 0;
    }
    for (;;) {
        dnas_socket = -1;
        dnas_socket = net_socket_create_forward(2, 1, 0);
        if (dnas_socket < 0) {
            goto fail;
        }
        if (func_L00_005663B0(dnas_socket, &address, 16) == 0) {
            break;
        }
        if (dnas_socket_error(*net_errno_ptr_forward()) == -0x259 || numeric != 0 || entry->h_addr_list[++address_index] == 0) {
            stop = 1;
            break;
        }
        net_socket_close_mp(dnas_socket, 0);
        bzero(&address, 16);
        address.sin_family = 2;
        address.sin_port = byte_swap_u16_wrapper_mp(port);
        bcopy(entry->h_addr_list[address_index], address.sin_addr, 4);
    }
    if (stop <= 0) {
        return 0;
    }
fail:
    ret = dnas_socket_error(*net_errno_ptr_forward());
out:
    if (dnas_socket >= 0) {
        net_socket_close_mp(dnas_socket, 0);
        dnas_socket = -1;
    }
    return ret;
}

/* Overwrite the temporary buffer with pseudorandom bytes. */
static __inline__ void wipe(u8 *buf, u32 n) {
    u32 i;

    for (i = 0; i < n; i++) {
        buf[i] = (u32)(((f32)dnas_random_menu() / 2147483520.0f) * 256.0f);
    }
}

/* Connect to the configured server, tunnelling through the proxy if
 * enabled. Complete the optional SSL handshake. Return zero or a negative error. */
s32 dnas_connect_server(void) {
    char method[9];
    char suffix[0x12];
    char *text;
    s32 alarm_id;
    s32 ret;
    s32 done;
    void *bio;
    s32 http_status;
    char *request;

    done = 0;
    if (dnas_connection_open != 0) {
        return -1;
    }
    alarm_id = dnas_arm_timeout();
    if (((DnasTransportConnectView *)&dnas_session)->proxy != 0) {
        ret = dnas_connect_host(((DnasTransportConnectView *)&dnas_session)->host, ((DnasTransportConnectView *)&dnas_session)->port);
        if (ret < 0) {
            if (alarm_id >= 0) {
                dnas_cancel_timeout();
            }
            return ret;
        }
        DNAS_BEGIN(func_L00_004F4830, 0, func_L00_004F9150);
        text = DNAS_STRING("CONNECT ");
        libc_strncpy(method, text, 9);
        text = DNAS_STRING(":443 HTTP/1.0");
        libc_strncpy(suffix, text, 0x12);
        text = DNAS_STRING("\r\n");
        libc_strncat(suffix, text, 0x12);
        libc_strncat(suffix, text, 0x12);
        DNAS_END(func_L00_004F4830, 0, func_L00_004F9150);
        ksnprintf(dnas_http_request_buffer, 0x21A, D_004ABA98, method, dnas_server_host, suffix);
        wipe(method, sizeof(method));
        wipe(suffix, sizeof(suffix));
        request = dnas_http_request_buffer;
        if (net_socket_send_call_mp(dnas_socket, (u8 *)request, libc_strlen(request), 0) < 0) {
            wipe(request, 0x21A);
            goto err;
        }
        wipe(request, 0x21A);
        http_status = dnas_read_http_status(dnas_socket);
        /* The proxy must acknowledge CONNECT before SSL starts. */
        if (http_status != 200) {
            if (http_status > 0) {
                ret = -0x25A;
            } else {
                ret = http_status;
            }
            goto fail;
        }
    } else {
        text = dnas_server_host;
        ret = dnas_connect_host(text, dnas_server_port);
        if (ret < 0) {
            if (alarm_id >= 0) {
                dnas_cancel_timeout();
            }
            return ret;
        }
    }
    dnas_connection_open = 1;
    if (dnas_ssl_enabled != 0) {
        ret = -0x262;
        SSL_CTX_ctrl(dnas_ssl_ctx, 0x20, 0x40000, 0);
        dnas_ssl = ssl_connection_new(dnas_ssl_ctx);
        if (dnas_ssl == 0) {
            goto fail;
        }
        ssl_set_info_callback(dnas_ssl, dnas_trace_handshake);
        ssl_set_message_callback(dnas_ssl, dnas_trace_alert, 0);
        ssl_set_connect_state(dnas_ssl);
        bio = bio_wrap_socket(dnas_socket, 0);
        if (bio == 0) {
            goto fail;
        }
        bio_set_callback(bio, dnas_trace_io_data);
        SSL_set_bio(dnas_ssl, bio, bio);
        do {
            switch (SSL_get_error(dnas_ssl, ssl_do_handshake(dnas_ssl))) {
            case 0:
                done = 1;
                break;
            case 6:
                break;
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 7:
            default:
                if (*net_errno_ptr_forward() == 0x71) {
                    goto err;
                }
                ret = -0x262;
                goto fail;
            }
        } while (!done);
    }
    if (alarm_id >= 0) {
        dnas_cancel_timeout();
    }
    return 0;
err:
    ret = dnas_socket_error(*net_errno_ptr_forward());
fail:
    if (alarm_id > 0) {
        dnas_cancel_timeout();
    }
    dnas_transport_close();
    return ret;
}
