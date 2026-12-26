/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct SslLink SslLink;
struct SslLink {
    char _p0[0x8];
    s32 write_cipher_suite;
    char _pC[0xC];
    s32 send_length;
    char _p1C[0x1F4];
    char write_rc4_state[0x214];
    u8 send_buffer;
};

extern void libc_memcpy(u8 *, u8 *, s32);
extern s32 libc_assert_fail(void *, s32, void *);
extern void rt_rc4_crypt(u8 *, u8 *, u32);
extern s32 ssl_record_mac(SslLink *, s32, u8 *, u8, u8 *, u32);
extern s32 str_ssllib_c[];
extern s32 ssl_assert_false_text[];
extern s32 str_rt_u4_byte_p_msg_p[];

/* Builds one record of the given type in the link's send buffer: header, data and MAC, then
   encrypts it. Returns the record's length. */
s32 ssl_write_record(SslLink *link, u8 type, u8 *data, u32 length) {
    u8 *s2;
    u8 *s6;
    u8 *base;
    u32 s0;
    s32 s4;
    u32 code;
    u32 len;
    u32 written;

    s32 r;

    s2 = (u8 *)link + link->send_length + 0x424;
    code = link->write_cipher_suite;
    len = length;
    s6 = s2;
    switch (code) {
    case 3:
    case 4:
        s4 = 0x10;
        break;
    case 5:
        s4 = 0x14;
        break;
    default:
        s4 = 0x10;
        libc_assert_fail(str_ssllib_c, 0x53B, ssl_assert_false_text);
        break;
    }

    *s2 = type;
    s0 = len + s4;
    *++s2 = 3;
    *++s2 = 0;
    *++s2 = s0 >> 8;
    *++s2 = s0;
    s2++;
    s0 -= s4;
    libc_memcpy(s2, data, len);
    base = s2;
    s2 += s0;
    r = ssl_record_mac(link, 1, s2, *s6, base, s0);
    s2 += r;
    s0 += s4;
    written = s2 - base;
    s4 = s2 - s6;
    rt_rc4_crypt((u8 *)link + 0x210, base, s0);
    if (written != s0) {
        libc_assert_fail(str_ssllib_c, 0x562, str_rt_u4_byte_p_msg_p);
    }
    link->send_length += s4;
    return s4;
}
