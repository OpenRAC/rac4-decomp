/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { u32 words[24]; } HashState;
typedef struct {
    u8 pad[0xE0];
    u8 secret[48];
    u8 gap[0x40];
    HashState sha;
    HashState md;
} State;

extern u8 str_clnt[], str_srvr[], ssl_record_pad_inner[], ssl_record_pad_outer[];
extern char str_ssllib_c[], str_unsigned_int_p_msg_p_msg[];
void rt_md5_update(HashState *, const void *, u32);
void rt_md5_final(u8 *, HashState *);
void rt_md5_init(HashState *);
void rt_sha1_update(HashState *, const void *, u32);
void rt_sha1_final(HashState *, u8 *, u32);
void rt_sha1_init(HashState *);
void libc_assert_fail(char *, s32, char *);

/* Computes the SSL 3.0 finished digest (16-byte MD5 then 20-byte SHA-1) over the handshake so
   far for the chosen sender and returns its length, 36. */
u32 ssl_finished_hash(State *link, s32 is_client, u8 *out, u32 capacity) {
    HashState md5;
    HashState sha1;
    u8 *p = out;
    md5 = link->md;
    rt_md5_update(&md5, is_client ? str_clnt : str_srvr, 4);
    rt_md5_update(&md5, link->secret, 48);
    rt_md5_update(&md5, ssl_record_pad_inner, 48);
    rt_md5_final(p, &md5);
    rt_md5_init(&md5);
    rt_md5_update(&md5, link->secret, 48);
    rt_md5_update(&md5, ssl_record_pad_outer, 48);
    rt_md5_update(&md5, p, 16);
    rt_md5_final(p, &md5);
    p += 16;
    sha1 = link->sha;
    rt_sha1_update(&sha1, is_client ? str_clnt : str_srvr, 4);
    rt_sha1_update(&sha1, link->secret, 48);
    rt_sha1_update(&sha1, ssl_record_pad_inner, 40);
    rt_sha1_final(&sha1, p, 20);
    rt_sha1_init(&sha1);
    rt_sha1_update(&sha1, link->secret, 48);
    rt_sha1_update(&sha1, ssl_record_pad_outer, 40);
    rt_sha1_update(&sha1, p, 20);
    rt_sha1_final(&sha1, p, 20);
    p += 20;
    if (p - out > capacity) {
        libc_assert_fail(str_ssllib_c, 1193, str_unsigned_int_p_msg_p_msg);
    }
    return p - out;
}
