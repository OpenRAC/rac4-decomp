/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct SslLink SslLink;
struct SslLink {
    char _p0[0xC];
    u32 read_cipher_suite;
    u32 receive_offset;
    u32 receive_length;
    char _p18[0x18];
    s32 error;
    char _p34[0x312 - 0x34];
    u8 read_rc4_state[0x414 - 0x312];
    u32 receive_capacity;
    char _p418[0x4];
    u8 *receive_buffer;
};

extern void libc_assert_fail(char *, s32, char *);
extern void *libc_memmove(u8 *, u8 *, s32);
extern void *libc_memcpy(void *, const void *, s32);
extern void rt_rc4_crypt(u8 *, u8 *, u32);
extern s32 ssl_check_record_mac(SslLink *, u8, u8 *, u32 *);
extern s32 ssl_read_change_cipher_spec(SslLink *, u8 *, s32);
extern s32 ssl_read_alert(SslLink *, u8 *, s32);
extern s32 ssl_process_handshake(SslLink *, u8 *, s32);
extern u32 ssl_read_app_data(SslLink *, s32, u32);
extern char str_ssllib_c[];
extern char str_p_ssl_server_msg_off_p[];
extern char str_ver_major_ssl_version_major[];
extern char str_ver_minor_ssl_version_minor[];
extern char ssl_assert_false_text[];

/* Takes received bytes into the link's buffer and processes each complete SSL 3.0 record:
   decrypts and checks it, then dispatches it by content type. Returns the number of bytes
   consumed. */
s32 ssl_process_records(SslLink *link, u8 *src, u32 len) {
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

    link->error = 0;
    while ((len != 0 || used != 0) && link->error == 0) {
        if (link->receive_offset != 0 && len != 0) {
            if (link->receive_length != 0) {
                libc_memmove(link->receive_buffer, link->receive_buffer + link->receive_offset, link->receive_length);
            }
            link->receive_offset = 0;
        }
        n = link->receive_capacity - link->receive_length - link->receive_offset;
        if (len < n) {
            n = len;
        }
        if (n != 0) {
            if (link->receive_capacity < link->receive_offset + link->receive_length + n) {
                link->error = -2;
                libc_assert_fail(str_ssllib_c, 0x287, str_p_ssl_server_msg_off_p);
                break;
            }
            libc_memcpy(link->receive_buffer + link->receive_offset + link->receive_length, src, n);
            len -= n;
            src += n;
            total += n;
            link->receive_length += n;
        } else if (used == 0) {
            break;
        }
        p = link->receive_buffer + link->receive_offset;
        used = 0;
        if (link->receive_length < 5) {
            continue;
        }
        type = *p++;
        major = *p++;
        minor = *p++;
        length = *p++;
        length <<= 8;
        length += *p++;
        if (major != 3 || minor != 0) {
            link->error = -2;
            if (major != 3) {
                libc_assert_fail(str_ssllib_c, 0x2B7, str_ver_major_ssl_version_major);
            }
            if (minor != 0) {
                libc_assert_fail(str_ssllib_c, 0x2B8, str_ver_minor_ssl_version_minor);
            }
            break;
        }
        rec = length + 5;
        if (link->receive_length < rec) {
            continue;
        }
        plen = length;
        switch (link->read_cipher_suite) {
        case 0:
            break;
        case 3:
        case 4:
        case 5:
            rt_rc4_crypt(link->read_rc4_state, p, length);
            if (ssl_check_record_mac(link, type, p, &plen) != 0) {
                link->error = -2;
            }
            break;
        default:
            link->error = -2;
            break;
        }
        if (link->error == 0) {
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
                libc_assert_fail(str_ssllib_c, 0x2F1, ssl_assert_false_text);
                break;
            }
        }
        used = rec;
        link->receive_offset += used;
        link->receive_length -= used;
    }
    if (link->receive_length >= link->receive_capacity) {
        link->error = -2;
        libc_assert_fail(str_ssllib_c, 0x301, ssl_assert_false_text);
    }
    return total;
}
