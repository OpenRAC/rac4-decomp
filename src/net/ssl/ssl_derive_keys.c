/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

/* Copies a 0x60-byte hash context by struct assignment and runs the keyed hash rounds for record types 3 and 4; other types assert. */
typedef struct {
    u64 w[12];
} Ctx60;

extern void libc_assert_fail(char *file, s32 line, char *expr);
extern void rt_sha1_init(void *);
extern void *rt_sha1_update(void *, const void *, s32);
extern void rt_sha1_final(u8 *ctx, u8 *out, u32 len);
extern void rt_md5_init(s32 *arg0);
extern void *rt_md5_update(void *, const void *, s32);
extern void rt_md5_final(void *, void *);
extern u8 ssl_key_salt_a[];
extern u8 ssl_key_salt_bb[];
extern u8 str_ccc[];
extern u8 str_dddd[];
extern char str_master_secret[];
extern char ssl_assert_derive_keys_text[];

/* Derives the MAC secrets and cipher keys for suites 3 and 4 from the master secret and random
   values (suite 3 uses the shortened export keys); any other suite asserts. */
void ssl_derive_keys(u8 *link)
{
    Ctx60 base;
    Ctx60 work;
    Ctx60 hc;
    u8 dig[0x14];
    u8 tmp[10];
    Ctx60 *w;
    Ctx60 *w4;

    if ((u32)(*(s32 *)(link + 4) - 3) < 2) {
        rt_md5_init((s32 *)&base);
        rt_md5_update(&base, link + 0xE0, 0x30);
        work = base;
        w = &work;
        rt_sha1_init(&hc);
        rt_sha1_update(&hc, ssl_key_salt_a, 1);
        rt_sha1_update(&hc, link + 0xE0, 0x30);
        rt_sha1_update(&hc, link + 0x90, 0x20);
        rt_sha1_update(&hc, link + 0x70, 0x20);
        rt_sha1_final((u8 *)&hc, dig, 0x14);
        rt_md5_update(w, dig, 0x14);
        rt_md5_final(link + 0x110, w);
        *w = base;
        rt_sha1_init(&hc);
        rt_sha1_update(&hc, ssl_key_salt_bb, 2);
        rt_sha1_update(&hc, link + 0xE0, 0x30);
        rt_sha1_update(&hc, link + 0x90, 0x20);
        rt_sha1_update(&hc, link + 0x70, 0x20);
        rt_sha1_final((u8 *)&hc, dig, 0x14);
        rt_md5_update(w, dig, 0x14);
        rt_md5_final(link + 0x120, w);
        *w = base;
        rt_sha1_init(&hc);
        rt_sha1_update(&hc, str_ccc, 3);
        rt_sha1_update(&hc, link + 0xE0, 0x30);
        rt_sha1_update(&hc, link + 0x90, 0x20);
        rt_sha1_update(&hc, link + 0x70, 0x20);
        rt_sha1_final((u8 *)&hc, dig, 0x14);
        rt_md5_update(w, dig, 0x14);
    }

    if (*(s32 *)(link + 4) == 4) {
        w4 = &work;
        rt_md5_final(link + 0x130, w4);
        *w4 = base;
        rt_sha1_init(&hc);
        rt_sha1_update(&hc, str_dddd, 4);
        rt_sha1_update(&hc, link + 0xE0, 0x30);
        rt_sha1_update(&hc, link + 0x90, 0x20);
        rt_sha1_update(&hc, link + 0x70, 0x20);
        rt_sha1_final((u8 *)&hc, dig, 0x14);
        rt_md5_update(w4, dig, 0x14);
        rt_md5_final(link + 0x140, w4);
    } else if (*(s32 *)(link + 4) == 3) {
        rt_md5_final(tmp, &work);
        rt_md5_init((s32 *)&work);
        rt_md5_update(&work, tmp, 5);
        rt_md5_update(&work, link + 0x70, 0x20);
        rt_md5_update(&work, link + 0x90, 0x20);
        rt_md5_final(link + 0x130, &work);
        rt_md5_init((s32 *)&work);
        rt_md5_update(&work, tmp + 5, 5);
        rt_md5_update(&work, link + 0x90, 0x20);
        rt_md5_update(&work, link + 0x70, 0x20);
        rt_md5_final(link + 0x140, &work);
    } else {
        libc_assert_fail(str_master_secret, 0x130, ssl_assert_derive_keys_text);
    }
}
