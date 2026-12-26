/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { char _p0[8]; u32 write_cipher_suite; u32 read_cipher_suite; char _p10[0x10]; u32 write_sequence_low; u32 write_sequence_high; u32 read_sequence_low; u32 read_sequence_high; } SslLink;

extern void libc_assert_fail(char *file, s32 line, char *expr);
extern void rt_sha1_init(void *);
extern void *rt_sha1_update(void *, const void *, s32);
extern void rt_sha1_final(u8 *ctx, u8 *out, u32 len);
extern void rt_md5_init(s32 *arg0);
extern void *rt_md5_update(void *, const void *, s32);
extern void rt_md5_final(u8 *out, void *ctx);
extern u8 ssl_record_pad_inner[];
extern u8 ssl_record_pad_outer[];
extern s32 str_ssllib_c[];
extern s32 ssl_assert_false_text[];

/* Computes the SSL 3.0 record MAC over the sequence number, type, length and data, for the write
   or read direction, advancing that sequence number. Returns the MAC size (16 or 20). */
s32 ssl_record_mac(SslLink *link, s32 is_write, u8 *out, u8 type, u8 *data, u32 length) {
    u8 msg[0xB];
    u8 *end;
    u8 hc0[0x60];
    u8 hc1[0x60];
    u8 *s1;
    u32 t2;
    u32 t3;
    u32 t4;
    u32 n;
    s32 ret;

    if (is_write != 0) {
        t3 = link->write_sequence_low;
        s1 = (u8 *)link + 0x110;
        t4 = link->write_cipher_suite;
        t2 = link->write_sequence_high;
        n = t3 + 1;
        link->write_sequence_low = n;
        if (n == 0) {
            link->write_sequence_high = t2 + 1;
        }
    } else {
        t3 = link->read_sequence_low;
        s1 = (u8 *)link + 0x120;
        t4 = link->read_cipher_suite;
        t2 = link->read_sequence_high;
        n = t3 + 1;
        link->read_sequence_low = n;
        if (n == 0) {
            link->read_sequence_high = t2 + 1;
        }
    }
    msg[0] = t2 >> 24;
    msg[1] = t2 >> 16;
    msg[2] = t2 >> 8;
    msg[3] = t2;
    msg[4] = t3 >> 24;
    msg[5] = t3 >> 16;
    msg[6] = t3 >> 8;
    msg[7] = t3;
    msg[8] = type;
    msg[9] = length >> 8;
    msg[10] = length;
    end = &msg[11];
    switch (t4) {
    case 3:
    case 4:
        ret = 0x10;
        rt_md5_init((s32 *)hc0);
        rt_md5_update(hc0, s1, 0x10);
        rt_md5_update(hc0, ssl_record_pad_inner, 0x30);
        rt_md5_update(hc0, msg, end - msg);
        rt_md5_update(hc0, data, length);
        rt_md5_final(out, hc0);
        rt_md5_init((s32 *)hc0);
        rt_md5_update(hc0, s1, 0x10);
        rt_md5_update(hc0, ssl_record_pad_outer, 0x30);
        rt_md5_update(hc0, out, 0x10);
        rt_md5_final(out, hc0);
        break;
    case 5:
        ret = 0x14;
        rt_sha1_init(hc1);
        rt_sha1_update(hc1, s1, 0x10);
        rt_sha1_update(hc1, ssl_record_pad_inner, 0x28);
        rt_sha1_update(hc1, msg, end - msg);
        rt_sha1_update(hc1, data, length);
        rt_sha1_final(hc1, out, 0x14);
        rt_sha1_init(hc1);
        rt_sha1_update(hc1, s1, 0x10);
        rt_sha1_update(hc1, ssl_record_pad_outer, 0x28);
        rt_sha1_update(hc1, out, 0x14);
        rt_sha1_final(hc1, out, 0x14);
        break;
    default:
        ret = 0;
        libc_assert_fail((char *)str_ssllib_c, 0x51A, (char *)ssl_assert_false_text);
        break;
    }
    return ret;
}
