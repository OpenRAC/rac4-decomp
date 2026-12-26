/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern char str_client_msg_c[];
extern char str_null_p_ssl_p_server_cert[];
extern void libc_assert_fail(char *file, s32 line, char *expr);
extern void *rt_sha1_update(void *,const void *,s32);
extern void *rt_md5_update(void *,const void *,s32);
extern s32 cert_key_length(void *arg0);
extern s32 cert_public_encrypt(u8 *arg0, s32 arg1, s32 arg2);

typedef struct {
    s32 w[12];
} PreMasterSecret;

/* Writes the client key exchange record: makes a 48-byte pre-master secret (version 3.0 plus
   random bytes), encrypts it with the server's public key and updates the handshake digests.
   Returns the record length, or 0 without a server certificate. */
s32 ssl_write_client_key_exchange(u8 *secure_link, u8 *buffer)
{
    u32 key_length;
    s32 i;
    u32 r;
    u32 v;
    u32 len;
    u8 *p;
    u8 *q;
    u8 *d9;
    u8 *d;
    void *link;
    s32 ret;

    link = *(void **)(secure_link + 0x34);
    if (link == 0) {
        libc_assert_fail(str_client_msg_c, 0x148, str_null_p_ssl_p_server_cert);
        link = *(void **)(secure_link + 0x34);
        if (link == 0) {
            goto fail;
        }
    }
    i = 0x30;
    key_length = cert_key_length(link);
    if (key_length == 0) {
fail:
        return 0;
    }
    p = secure_link + 0xE0;
    do {
        p -= 1;
        i -= 4;
        r = ((u32 (*)(void)) *(s32 *)(secure_link + 0x48))();
        *p = (u8)r;
        v = r >> 8;
        p -= 1;
        *p = (u8)v;
        v = r >> 16;
        p -= 1;
        *p = (u8)v;
        v = r >> 24;
        p -= 1;
        *p = (u8)v;
    } while (i != 0);
    len = key_length + 4;
    secure_link[0xB0] = 3;
    secure_link[0xB1] = 0;
    buffer[0] = 0x16;
    buffer[1] = 3;
    buffer[3] = (u8)(len >> 8);
    buffer[2] = 0;
    buffer[4] = (u8)len;
    q = buffer + 5;
    q[0] = 0x10;
    buffer[6] = (u8)(key_length >> 16);
    buffer[7] = (u8)(key_length >> 8);
    buffer[8] = (u8)key_length;
    i = key_length - 0x30;
    d9 = buffer + 9;
    if (i != 0) {
        do {
            do {
                v = ((u32 (*)(void)) *(s32 *)(secure_link + 0x48))();
                v &= 0xFF;
            } while (v == 0);
            i -= 1;
            d9[i] = (u8)v;
        } while (i != 0);
    }
    p = d9 + key_length;
    d9[1] = 2;
    d9[0] = 0;
    d = p - 0x30;
    ret = p - buffer;
    d[-1] = 0;
    *(PreMasterSecret *)d = *(PreMasterSecret *)(secure_link + 0xB0);
    cert_public_encrypt(*(u8 **)(secure_link + 0x34), (s32)d9, key_length);
    rt_md5_update(secure_link + 0x1B0, q, len);
    rt_sha1_update(secure_link + 0x150, q, len);
    return ret;
}
