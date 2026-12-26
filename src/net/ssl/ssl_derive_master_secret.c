/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Type1 {
    u64 d[12];
} Type1;

extern void rt_sha1_init(void *);
extern void *rt_sha1_update(void *, const void *, s32);
extern void rt_sha1_final(void *ctx, void *out, u32 len);
extern void rt_md5_init(void *arg0);
extern void *rt_md5_update(void *, const void *, s32);
extern void rt_md5_final(void *, void *);
extern s32 ssl_key_salt_a[];
extern s32 ssl_key_salt_bb[];
extern s32 str_ccc[];

/* Derives the 48-byte master secret from the pre-master secret and the two random values with
   the SSL 3.0 MD5 and SHA-1 construction. */
void ssl_derive_master_secret(u8 *master_secret, u8 *pre_master_secret, u8 *first_random, u8 *second_random)
{
    Type1 sp0;
    Type1 sp60;
    Type1 spC0;
    u8 sp120[0x14];
    Type1 *p;

    rt_md5_init(&sp0);
    rt_md5_update(&sp0, pre_master_secret, 0x30);

    sp60 = sp0;
    p = &sp60;
    rt_sha1_init(&spC0);
    rt_sha1_update(&spC0, ssl_key_salt_a, 1);
    rt_sha1_update(&spC0, pre_master_secret, 0x30);
    rt_sha1_update(&spC0, first_random, 0x20);
    rt_sha1_update(&spC0, second_random, 0x20);
    rt_sha1_final(&spC0, sp120, 0x14);
    rt_md5_update(p, sp120, 0x14);
    rt_md5_final(master_secret, p);

    *p = sp0;
    rt_sha1_init(&spC0);
    rt_sha1_update(&spC0, ssl_key_salt_bb, 2);
    rt_sha1_update(&spC0, pre_master_secret, 0x30);
    rt_sha1_update(&spC0, first_random, 0x20);
    rt_sha1_update(&spC0, second_random, 0x20);
    rt_sha1_final(&spC0, sp120, 0x14);
    rt_md5_update(p, sp120, 0x14);
    rt_md5_final(master_secret + 0x10, p);

    *p = sp0;
    rt_sha1_init(&spC0);
    rt_sha1_update(&spC0, str_ccc, 3);
    rt_sha1_update(&spC0, pre_master_secret, 0x30);
    rt_sha1_update(&spC0, first_random, 0x20);
    rt_sha1_update(&spC0, second_random, 0x20);
    rt_sha1_final(&spC0, sp120, 0x14);
    rt_md5_update(p, sp120, 0x14);
    rt_md5_final(master_secret + 0x20, p);
}
