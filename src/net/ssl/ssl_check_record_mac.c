/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { s32 f0; s32 f4; s32 f8; u32 read_cipher_suite; } SslLink;
extern char str_client_msg_c[];
extern char ssl_client_assert_false_text[];
extern void libc_assert_fail(void *, s32, void *);
extern s32 ssl_record_mac(SslLink *, s32, u8 *, u8, u8 *, u32);
extern s32 libc_memcmp(void *, void *, s32);
/* Checks the MAC at the end of a received record; stores the payload length back through len.
   Returns 0 when it matches, -1 if the record is too short. */
s32 ssl_check_record_mac(SslLink *link, u8 type, u8 *record, u32 *len) {
    u8 mac[0x20];
    u32 mac_length;
    u32 payload_length;
    s32 r;
    switch (link->read_cipher_suite) {
    case 3:
    case 4:
        mac_length = 0x10;
        break;
    case 5:
        mac_length = 0x14;
        break;
    default:
        libc_assert_fail(str_client_msg_c, 0x24A, ssl_client_assert_false_text);
        mac_length = 0;
        break;
    }
    if (*len < mac_length) {
        return -1;
    }
    payload_length = *len - mac_length;
    r = ssl_record_mac(link, 0, mac, type, record, payload_length);
    *len = payload_length;
    return libc_memcmp(record + payload_length, mac, r);
}
