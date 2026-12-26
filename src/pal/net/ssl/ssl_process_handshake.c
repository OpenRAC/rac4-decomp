/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 state;
    u8 pad04[0x14C];
    u8 first[0x60], second[0x60];
} Context;
extern s32 ssl_read_server_hello(Context *, u8 *, u32);
extern s32 ssl_read_certificate(Context *, u8 *, u32);
extern s32 ssl_read_server_hello_done(Context *, u8 *, u32);
extern s32 ssl_verify_finished(void *, u8 *, u32);
extern void libc_assert_fail(char *, s32, char *);
extern void rt_md5_update(void *, u8 *, u32);
extern void rt_sha1_update(u8 *, u8 *, u32);
extern char str_ssllib_c_pal[], ssl_assert_false_text_pal[], str_n_parse_size_n_msg_len[], str_n_parsed_n_msg_size[];

/* Processes the handshake messages in one record, adding each to both handshake digests. Returns
   the bytes consumed, or -2 if the framing is wrong. */
s32 ssl_process_handshake(Context *link, u8 *cursor, u32 record_length)
{
    u32 total = 0;
    if (record_length < 4)
        return -2;
    while (total < record_length) {
        u8 *record = cursor;
        u32 length, used;
        u32 type = record[0];
        cursor = record + 4;
        total += 4;
        length = record[1];
        length <<= 8;
        length += record[2];
        length <<= 8;
        length += record[3];
        if (total + length > record_length)
            return -2;
        used = length;
        switch (type) {
        case 2:
            used = ssl_read_server_hello(link, cursor, length);
            break;
        case 11:
            used = ssl_read_certificate(link, cursor, length);
            break;
        case 14:
            used = ssl_read_server_hello_done(link, cursor, length);
            break;
        case 20:
            if (!ssl_verify_finished(link, cursor, length)) {
                if (link->state == 17)
                    link->state = 19;
                else if (link->state == 20)
                    link->state = 21;
                else
                    libc_assert_fail(str_ssllib_c_pal, 0x35E, ssl_assert_false_text_pal);
            } else
                libc_assert_fail(str_ssllib_c_pal, 0x364, ssl_assert_false_text_pal);
            break;
        case 0:
        case 1:
        case 12:
        case 13:
        case 16:
        default:
            break;
        }
        if (used != length)
            libc_assert_fail(str_ssllib_c_pal, 0x369, str_n_parse_size_n_msg_len);
        cursor += used;
        total += used;
        rt_md5_update(link->second, record, cursor - record);
        rt_sha1_update(link->first, record, cursor - record);
    }
    if (total != record_length)
        libc_assert_fail(str_ssllib_c_pal, 0x377, str_n_parsed_n_msg_size);
    return total;
}
