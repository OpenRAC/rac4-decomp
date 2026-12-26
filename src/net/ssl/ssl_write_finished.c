/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void libc_assert_fail(char *file, s32 line, char *expr);
extern void rt_rc4_crypt(u8 *arg0, u8 *arg1, u32 arg2);
extern void *rt_sha1_update(void *, const void *, s32);
extern void *rt_md5_update(void *, const void *, s32);
extern s32 ssl_finished_hash(s32, s32, void *, s32);
extern s32 ssl_record_mac(void *, s32, u8 *, u8, u8 *, u32);
extern char str_client_msg_c[];
extern char ssl_client_assert_false_text[];
extern char str_rt_u1_byte_p_msg_p[];

/* Writes the finished handshake record with its handshake digest and MAC, encrypts it and
   returns its length. */
s32 ssl_write_finished(u8 *link, u8 *buffer) {
    u8 *p;
    u8 *start;
    u8 *hdr;
    s32 n;
    u32 body;
    s32 total;
    s32 ret;

    p = buffer;
    hdr = p;
    switch (*(u32 *)(link + 8)) {
    case 3:
    case 4:
        n = 0x10;
        break;
    case 5:
        n = 0x14;
        break;
    default:
        libc_assert_fail(str_client_msg_c, 0x1F1, ssl_client_assert_false_text);
        n = 0x10;
        break;
    }
    *p++ = 0x16;
    *p++ = 3;
    *p++ = 0;
    *p++ = 0;
    body = n + 0x28;
    *p++ = body;
    body -= n;
    start = p;
    body -= 4;
    *p++ = 0x14;
    *p++ = body >> 16;
    *p++ = body >> 8;
    *p++ = body;
    p += ssl_finished_hash((s32)link, 1, p, 0x24);
    total = p - start;
    rt_md5_update(link + 0x1B0, start, total);
    rt_sha1_update(link + 0x150, start, total);
    body += 4;
    p += ssl_record_mac(link, 1, p, *hdr, start, body);
    body += n;
    rt_rc4_crypt(link + 0x210, start, body);
    ret = p - hdr;
    if (((p - start) & 0xFF) != body) {
        libc_assert_fail(str_client_msg_c, 0x226, str_rt_u1_byte_p_msg_p);
    }
    return ret;
}
