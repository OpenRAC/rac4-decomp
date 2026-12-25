/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct { s32 f0; s32 f4; s32 f8; u32 fC; } Sess;
extern char D_00199DF8[];
extern char D_00199E60[];
extern void libc_assert_fail(void *, s32, void *);
extern s32 ssl_record_mac(Sess *, s32, u8 *, u8, u8 *, u32);
extern s32 func_0011A2DC(void *, void *, s32);
/* Checks the MAC at the end of a received record; stores the payload length back through len.
   Returns 0 when it matches, -1 if the record is too short. */
s32 ssl_check_record_mac(Sess *link, u8 type, u8 *record, u32 *len) {
    u8 mac[0x20];
    u32 mac_length;
    u32 payload_length;
    s32 r;
    switch (link->fC) {
    case 3:
    case 4:
        mac_length = 0x10;
        break;
    case 5:
        mac_length = 0x14;
        break;
    default:
        libc_assert_fail(D_00199DF8, 0x24A, D_00199E60);
        mac_length = 0;
        break;
    }
    if (*len < mac_length) {
        return -1;
    }
    payload_length = *len - mac_length;
    r = ssl_record_mac(link, 0, mac, type, record, payload_length);
    *len = payload_length;
    return func_0011A2DC(record + payload_length, mac, r);
}
