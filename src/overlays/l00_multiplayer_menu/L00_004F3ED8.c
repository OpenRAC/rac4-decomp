/* cflags: @ee296 @eeas -O2 -G0 -fno-strict-aliasing */
/* Ported from rac3-decomp's src/levels/39_multiplayer_menu/L39_004B5950.c (GPL-3.0), the same code in both games. One file, because the compiler
 * knows of the functions above in the same file that they do not throw, and that changes the branches
 * after calls to them. */
#include "common.h"
#include "dnas.h"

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

extern DnasTimeoutState D_004885B0;
extern DnasAlarm D_00498D84;
extern void func_L00_004F3EA0(void);
extern s32 func_0012E978(long, void *, s32);
extern s32 func_0012EB98(s32);
extern s32 func_00126BC0(s32);
extern s32 D_00498D74;
extern s32 D_00498D80;
extern void func_00126BF0(s32);
extern u16 func_L00_00566370(u16);
extern s32 func_L00_00566318(char *, void *);
extern DnasHostEntry *func_L00_005662F0(char *);
extern s32 *func_L00_00566250(void);
extern s32 func_L00_004F5440(s32);
extern s32 *func_L00_00566230(void);
extern s32 func_L00_004F53C0(s32);
extern s32 func_L00_00566440(s32, s32);
extern s32 func_L00_00566488(s32, s32, s32);
extern s32 func_L00_005663B0(s32, void *, s32);
extern void func_0011AFC8(void *, void *, s32);
extern void func_0011AC48(void *, void *, s32);
extern s32 func_001294A8(char *, s32, char *, ...);
extern s32 func_0011AB04(char *);
extern long func_L00_00566410(s32, u8 *, s32, s32);
extern s32 func_L00_004F5520(s32);
extern s32 func_L00_004FFD68(void *, s32, s32, s32);
extern void *func_L00_004FF5E0(void *);
extern void func_L00_00500CC0(void *, void *);
extern void func_L00_00500CC8(void *, void *, s32);
extern void func_L00_005009D0(void *);
extern void *func_L00_004F72C0(s32, s32);
extern void func_L00_004F7290(void *, void *);
extern void func_L00_004FF9B8(void *, void *, void *);
extern s32 func_L00_00500930(void *);
extern s32 func_L00_00500798(void *, s32);
extern s32 func_L00_004F5150(void);
extern s32 func_L00_0050CA78(void);
extern void func_L00_004F5A88(void *);
extern s32 func_L00_004F6008();
extern long func_L00_004F6FE8(void *, s32, u8 *, s32, long, long);
extern s32 D_00498D78;
extern s32 D_00498D88;
extern void *D_00498D8C;
extern void *D_00498D90;
extern char D_00466090[];
extern u16 D_00466290;
extern char D_00466298[];
extern char D_004ABA98[];

/* Schedule the connection timeout if enabled and idle. Return the alarm ID or
 * -1 when skipped. */
s32 func_L00_004F3ED8(void) {
    DnasTimeoutState *session = &D_004885B0;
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
    address.sin_port = func_L00_00566370(port);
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
        D_00498D74 = -1;
        D_00498D74 = func_L00_00566488(2, 1, 0);
        if (D_00498D74 < 0) {
            goto fail;
        }
        if (func_L00_005663B0(D_00498D74, &address, 16) == 0) {
            break;
        }
        if (func_L00_004F53C0(*func_L00_00566230()) == -0x259 || numeric != 0 || entry->h_addr_list[++address_index] == 0) {
            stop = 1;
            break;
        }
        func_L00_00566440(D_00498D74, 0);
        bzero(&address, 16);
        address.sin_family = 2;
        address.sin_port = func_L00_00566370(port);
        bcopy(entry->h_addr_list[address_index], address.sin_addr, 4);
    }
    if (stop <= 0) {
        return 0;
    }
fail:
    ret = func_L00_004F53C0(*func_L00_00566230());
out:
    if (D_00498D74 >= 0) {
        func_L00_00566440(D_00498D74, 0);
        D_00498D74 = -1;
    }
    return ret;
}

/* Overwrite the temporary buffer with pseudorandom bytes. */
static __inline__ void wipe(u8 *buf, u32 n) {
    u32 i;

    for (i = 0; i < n; i++) {
        buf[i] = (u32)(((f32)func_L00_0050CA78() / 2147483520.0f) * 256.0f);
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
    if (((DnasTransportConnectView *)&D_004885B0)->proxy != 0) {
        ret = func_L00_004F45B0(((DnasTransportConnectView *)&D_004885B0)->host, ((DnasTransportConnectView *)&D_004885B0)->port);
        if (ret < 0) {
            if (alarm_id >= 0) {
                func_L00_004F3F50();
            }
            return ret;
        }
        DNAS_BEGIN(func_L00_004F4830, 0, func_L00_004F9150);
        text = DNAS_STRING("CONNECT ");
        func_0011AFC8(method, text, 9);
        text = DNAS_STRING(":443 HTTP/1.0");
        func_0011AFC8(suffix, text, 0x12);
        text = DNAS_STRING("\r\n");
        func_0011AC48(suffix, text, 0x12);
        func_0011AC48(suffix, text, 0x12);
        DNAS_END(func_L00_004F4830, 0, func_L00_004F9150);
        func_001294A8(D_00466298, 0x21A, D_004ABA98, method, D_00466090, suffix);
        wipe(method, sizeof(method));
        wipe(suffix, sizeof(suffix));
        request = D_00466298;
        if (func_L00_00566410(D_00498D74, (u8 *)request, func_0011AB04(request), 0) < 0) {
            wipe(request, 0x21A);
            goto err;
        }
        wipe(request, 0x21A);
        http_status = func_L00_004F5520(D_00498D74);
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
        text = D_00466090;
        ret = func_L00_004F45B0(text, D_00466290);
        if (ret < 0) {
            if (alarm_id >= 0) {
                func_L00_004F3F50();
            }
            return ret;
        }
    }
    D_00498D78 = 1;
    if (D_00498D88 != 0) {
        ret = -0x262;
        func_L00_004FFD68(D_00498D8C, 0x20, 0x40000, 0);
        D_00498D90 = func_L00_004FF5E0(D_00498D8C);
        if (D_00498D90 == 0) {
            goto fail;
        }
        func_L00_00500CC0(D_00498D90, func_L00_004F5A88);
        func_L00_00500CC8(D_00498D90, func_L00_004F6008, 0);
        func_L00_005009D0(D_00498D90);
        bio = func_L00_004F72C0(D_00498D74, 0);
        if (bio == 0) {
            goto fail;
        }
        func_L00_004F7290(bio, func_L00_004F6FE8);
        func_L00_004FF9B8(D_00498D90, bio, bio);
        do {
            switch (func_L00_00500798(D_00498D90, func_L00_00500930(D_00498D90))) {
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
