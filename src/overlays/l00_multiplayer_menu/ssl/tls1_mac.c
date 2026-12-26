/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct {
    u8 type;
    u8 pad1[3];
    u32 length;
    u8 pad8[8];
    void *payload;
} Ssl3Record;

void *func_0051AF50(void *arg0);
s32 func_0051A6E0(void *arg0);
s32 hmac_init(void *arg0, u8 *arg1, s32 arg2, s32 arg3);
void hmac_update(void *arg0, void *arg1, u32 arg2);
s32 hmac_final(void *arg0, s32 arg1, s32 *arg2);

/* Computes the TLS record HMAC of the read or write direction, steps that direction's sequence
   number and returns the MAC length, or 0 on failure. */
s32 tls1_mac(u8 *ssl, s32 md, s32 is_send) {
    u8 header[5];
    s32 md_size;
    void *hmac;
    Ssl3Record *record;
    u8 *mac_secret;
    u8 *sequence;
    s32 i;
    u8 *p;

    if (is_send != 0) {
        u8 *base = *(u8 **)(ssl + 0x54);
        hmac = *(void **)(ssl + 0x78);
        record = (Ssl3Record *)(base + 0xCC);
        mac_secret = base + 0x30;
        sequence = base + 0x28;
    } else {
        u8 *base = *(u8 **)(ssl + 0x54);
        hmac = *(void **)(ssl + 0x6C);
        record = (Ssl3Record *)(base + 0xB4);
        mac_secret = base + 0x14;
        sequence = base + 0xC;
    }
    md_size = func_0051A6E0(func_0051AF50(hmac));
    header[0] = record->type;
    header[1] = 3;
    header[2] = 1;
    header[3] = record->length >> 8;
    header[4] = record->length;
    if (hmac_init(hmac, mac_secret, md_size, 0) == 0) {
        return 0;
    }
    hmac_update(hmac, sequence, 8);
    hmac_update(hmac, header, 5);
    hmac_update(hmac, record->payload, record->length);
    if (hmac_final(hmac, md, &md_size) == 0) {
        return 0;
    }
    for (i = 7; i >= 0; i--) {
        if (++sequence[i] != 0) {
            break;
        }
    }
    return md_size;
}
