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
extern void func_L00_004F9150(s32, s32, s32, u32);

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
extern DnasAlarm D_00498D84;
extern void func_L00_004F3EA0(void);
extern s32 func_0012E978(long, void *, s32);
extern s32 func_0012EB98(s32);
extern s32 func_00126BC0(s32);
extern s32 dnas_socket;
extern s32 D_00498D80;
extern void func_00126BF0(s32);
extern u16 byte_swap_u16_wrapper_mp(u16);
extern s32 func_L00_00566318(char *, void *);
extern DnasHostEntry *func_L00_005662F0(char *);
extern s32 *func_L00_00566250(void);
extern s32 func_L00_004F5440(s32);
extern s32 *func_L00_00566230(void);
extern s32 func_L00_004F53C0(s32);
extern s32 func_L00_00566440(s32, s32);
extern s32 func_L00_00566488(s32, s32, s32);
extern s32 func_L00_005663B0(s32, void *, s32);
extern void libc_strncpy(void *, void *, s32);
extern void libc_strncat(void *, void *, s32);
extern s32 ksnprintf(char *, s32, char *, ...);
extern s32 libc_strlen(char *);
extern long func_L00_00566410(s32, u8 *, s32, s32);
extern s32 func_L00_004F5520(s32);
extern s32 SSL_CTX_ctrl(void *, s32, s32, s32);
extern void *ssl_connection_new(void *);
extern void func_L00_00500CC0(void *, void *);
extern void func_L00_00500CC8(void *, void *, s32);
extern void ssl_set_connect_state(void *);
extern void *bio_wrap_socket(s32, s32);
extern void func_L00_004F7290(void *, void *);
extern void SSL_set_bio(void *, void *, void *);
extern s32 ssl_do_handshake(void *);
extern s32 SSL_get_error(void *, s32);
extern s32 func_L00_004F5150(void);
extern s32 dnas_random_menu(void);
extern void func_L00_004F5A88(void *);
extern s32 func_L00_004F6008();
extern long func_L00_004F6FE8(void *, s32, u8 *, s32, long, long);
extern s32 D_00498D78;
extern s32 dnas_ssl_enabled;
extern void *dnas_ssl_ctx;
extern void *dnas_ssl;
extern char dnas_server_host[];
extern u16 dnas_server_port;
extern char D_00466298[];
extern char D_004ABA98[];

/* Schedule the connection timeout if enabled and idle. Return the alarm ID or
 * -1 when skipped. */
s32 func_L00_004F3ED8(void) {
    DnasTimeoutState *session = &dnas_session;
    DnasAlarm *alarm;

    if (session->timeout_ticks != 0) {
        alarm = &D_00498D84;
        if (alarm->id < 0 && session->timeout_disabled == 0) {
            return alarm->id = func_0012E978(session->timeout_ticks, func_L00_004F3EA0, 0);
        }
    }
    return -1;
}

/* Cancel the active timeout and mark its ID unused. */
void func_L00_004F3F50(void) {
    DnasAlarm *alarm = &D_00498D84;
    s32 alarm_id = alarm->id;
    if (alarm_id >= 0) {
        func_0012EB98(alarm_id);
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
s32 func_L00_004F45B0(char *host, u16 port) {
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
    numeric = func_L00_00566318(host, address.sin_addr);
    address_index = 0;
    if (!numeric) {
        func_00126BC0(D_00498D80);
        entry = func_L00_005662F0(host);
        func_00126BF0(D_00498D80);
        if (entry == 0) {
            ret = func_L00_004F5440(*func_L00_00566250());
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
        dnas_socket = func_L00_00566488(2, 1, 0);
        if (dnas_socket < 0) {
            goto fail;
        }
        if (func_L00_005663B0(dnas_socket, &address, 16) == 0) {
            break;
        }
        if (func_L00_004F53C0(*func_L00_00566230()) == -0x259 || numeric != 0 || entry->h_addr_list[++address_index] == 0) {
            stop = 1;
            break;
        }
        func_L00_00566440(dnas_socket, 0);
        bzero(&address, 16);
        address.sin_family = 2;
        address.sin_port = byte_swap_u16_wrapper_mp(port);
        bcopy(entry->h_addr_list[address_index], address.sin_addr, 4);
    }
    if (stop <= 0) {
        return 0;
    }
fail:
    ret = func_L00_004F53C0(*func_L00_00566230());
out:
    if (dnas_socket >= 0) {
        func_L00_00566440(dnas_socket, 0);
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
s32 func_L00_004F4830(void) {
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
    if (D_00498D78 != 0) {
        return -1;
    }
    alarm_id = func_L00_004F3ED8();
    if (((DnasTransportConnectView *)&dnas_session)->proxy != 0) {
        ret = func_L00_004F45B0(((DnasTransportConnectView *)&dnas_session)->host, ((DnasTransportConnectView *)&dnas_session)->port);
        if (ret < 0) {
            if (alarm_id >= 0) {
                func_L00_004F3F50();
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
        ksnprintf(D_00466298, 0x21A, D_004ABA98, method, dnas_server_host, suffix);
        wipe(method, sizeof(method));
        wipe(suffix, sizeof(suffix));
        request = D_00466298;
        if (func_L00_00566410(dnas_socket, (u8 *)request, libc_strlen(request), 0) < 0) {
            wipe(request, 0x21A);
            goto err;
        }
        wipe(request, 0x21A);
        http_status = func_L00_004F5520(dnas_socket);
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
        ret = func_L00_004F45B0(text, dnas_server_port);
        if (ret < 0) {
            if (alarm_id >= 0) {
                func_L00_004F3F50();
            }
            return ret;
        }
    }
    D_00498D78 = 1;
    if (dnas_ssl_enabled != 0) {
        ret = -0x262;
        SSL_CTX_ctrl(dnas_ssl_ctx, 0x20, 0x40000, 0);
        dnas_ssl = ssl_connection_new(dnas_ssl_ctx);
        if (dnas_ssl == 0) {
            goto fail;
        }
        func_L00_00500CC0(dnas_ssl, func_L00_004F5A88);
        func_L00_00500CC8(dnas_ssl, func_L00_004F6008, 0);
        ssl_set_connect_state(dnas_ssl);
        bio = bio_wrap_socket(dnas_socket, 0);
        if (bio == 0) {
            goto fail;
        }
        func_L00_004F7290(bio, func_L00_004F6FE8);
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
                if (*func_L00_00566230() == 0x71) {
                    goto err;
                }
                ret = -0x262;
                goto fail;
            }
        } while (!done);
    }
    if (alarm_id >= 0) {
        func_L00_004F3F50();
    }
    return 0;
err:
    ret = func_L00_004F53C0(*func_L00_00566230());
fail:
    if (alarm_id > 0) {
        func_L00_004F3F50();
    }
    func_L00_004F5150();
    return ret;
}
