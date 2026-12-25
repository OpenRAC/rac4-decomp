/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"

typedef struct Conn Conn;
struct Conn {
    char _p0[0xC];
    u32 fC;
    u32 f10;
    u32 f14;
    char _p18[0x18];
    s32 f30;
    char _p34[0x312 - 0x34];
    u8 f312[0x414 - 0x312];
    u32 f414;
    char _p418[0x4];
    u8 *f41C;
};

extern void libc_assert_fail(char *, s32, char *);
extern void *func_0011A41C(u8 *, u8 *, s32);
extern void *libc_memcpy(void *, const void *, s32);
extern void rt_rc4_crypt(u8 *, u8 *, u32);
extern s32 ssl_check_record_mac(Conn *, u8, u8 *, u32 *);
extern s32 ssl_read_change_cipher_spec(Conn *, u8 *, s32);
extern s32 ssl_read_alert(Conn *, u8 *, s32);
extern s32 ssl_process_handshake(Conn *, u8 *, s32);
extern u32 ssl_read_app_data(Conn *, s32, u32);
extern char D_00199F28[];
extern char D_0019A070[];
extern char D_0019A0C8[];
extern char D_0019A0E8[];
extern char D_0019A108[];

/* Takes received bytes into the link's buffer and processes each complete SSL 3.0 record:
   decrypts and checks it, then dispatches it by content type. Returns the number of bytes
   consumed. */
s32 ssl_process_records(Conn *link, u8 *src, u32 len) {
    u32 used = 0;
    s32 total = 0;
    u32 n;
    u8 *p;
    u32 length;
    u8 type;
    u8 major;
    u8 minor;
    u32 rec;
    u32 plen;

    link->f30 = 0;
    while ((len != 0 || used != 0) && link->f30 == 0) {
        if (link->f10 != 0 && len != 0) {
            if (link->f14 != 0) {
                func_0011A41C(link->f41C, link->f41C + link->f10, link->f14);
            }
            link->f10 = 0;
        }
        n = link->f414 - link->f14 - link->f10;
        if (len < n) {
            n = len;
        }
        if (n != 0) {
            if (link->f414 < link->f10 + link->f14 + n) {
                link->f30 = -2;
                libc_assert_fail(D_00199F28, 0x287, D_0019A070);
                break;
            }
            libc_memcpy(link->f41C + link->f10 + link->f14, src, n);
            len -= n;
            src += n;
            total += n;
            link->f14 += n;
        } else if (used == 0) {
            break;
        }
        p = link->f41C + link->f10;
        used = 0;
        if (link->f14 < 5) {
            continue;
        }
        type = *p++;
        major = *p++;
        minor = *p++;
        length = *p++;
        length <<= 8;
        length += *p++;
        if (major != 3 || minor != 0) {
            link->f30 = -2;
            if (major != 3) {
                libc_assert_fail(D_00199F28, 0x2B7, D_0019A0C8);
            }
            if (minor != 0) {
                libc_assert_fail(D_00199F28, 0x2B8, D_0019A0E8);
            }
            break;
        }
        rec = length + 5;
        if (link->f14 < rec) {
            continue;
        }
        plen = length;
        switch (link->fC) {
        case 0:
            break;
        case 3:
        case 4:
        case 5:
            rt_rc4_crypt(link->f312, p, length);
            if (ssl_check_record_mac(link, type, p, &plen) != 0) {
                link->f30 = -2;
            }
            break;
        default:
            link->f30 = -2;
            break;
        }
        if (link->f30 == 0) {
            switch (type) {
            case 20:
                ssl_read_change_cipher_spec(link, p, plen);
                break;
            case 21:
                ssl_read_alert(link, p, plen);
                break;
            case 22:
                ssl_process_handshake(link, p, plen);
                break;
            case 23:
                ssl_read_app_data(link, (s32)p, plen);
                break;
            default:
                libc_assert_fail(D_00199F28, 0x2F1, D_0019A108);
                break;
            }
        }
        used = rec;
        link->f10 += used;
        link->f14 -= used;
    }
    if (link->f14 >= link->f414) {
        link->f30 = -2;
        libc_assert_fail(D_00199F28, 0x301, D_0019A108);
    }
    return total;
}
