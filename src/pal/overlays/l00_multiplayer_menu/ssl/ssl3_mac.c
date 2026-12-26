/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct SslRecord {
    u8 f0;
    u8 pad1[3];
    u32 length;
    u8 pad8[8];
    u8 *data;
} SslRecord;

typedef struct SslConnection {
    u8 pad0[0x54];
    u8 *f54;
    u8 pad58[0x68 - 0x58];
    u32 f68;
    void *f6C;
    u8 pad70[4];
    u32 f74;
    void *f78;
} SslConnection;

extern char ssl3_pad_1[];
extern char ssl3_pad_2[];

extern s32 evp_digest_init_ntsc(void *arg0, void *arg1);
extern void evp_digest_update(void *arg0, void *arg1, u32 arg2);
extern void evp_digest_final(void *arg0, void *arg1, u32 *arg2);

/* Computes the SSL 3.0 record MAC of the read or write direction (the third argument says which)
   into md, steps that direction's 8-byte sequence number and returns the MAC length. */
u32 ssl3_mac(SslConnection *ssl, u8 *md, s32 is_send) {
    u8 record_type;
    u32 md_size;
    u8 *sequence;
    SslRecord *record;
    u8 *mac_secret;
    void *hash;
    u32 pad_length;
    s32 i;

    if (is_send != 0) {
        record = (SslRecord *)(ssl->f54 + 0xCC);
        mac_secret = ssl->f54 + 0x30;
        hash = ssl->f78;
        sequence = ssl->f54 + 0x28;
        md_size = ssl->f74;
    } else {
        record = (SslRecord *)(ssl->f54 + 0xB4);
        hash = ssl->f6C;
        mac_secret = ssl->f54 + 0x14;
        sequence = ssl->f54 + 0xC;
        md_size = ssl->f68;
    }
    pad_length = (0x30 / md_size) * md_size;
    evp_digest_init_ntsc(hash, 0);
    evp_digest_update(hash, mac_secret, md_size);
    evp_digest_update(hash, ssl3_pad_1, pad_length);
    evp_digest_update(hash, sequence, 8);
    record_type = record->f0;
    evp_digest_update(hash, &record_type, 1);
    md[0] = record->length >> 8;
    md[1] = record->length;
    evp_digest_update(hash, md, 2);
    evp_digest_update(hash, record->data, record->length);
    evp_digest_final(hash, md, 0);
    evp_digest_init_ntsc(hash, 0);
    evp_digest_update(hash, mac_secret, md_size);
    evp_digest_update(hash, ssl3_pad_2, pad_length);
    evp_digest_update(hash, md, md_size);
    evp_digest_final(hash, md, &md_size);
    for (i = 7; i >= 0; i--) {
        if (++sequence[i] != 0) {
            break;
        }
    }
    return md_size;
}
