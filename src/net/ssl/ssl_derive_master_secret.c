/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct Type1 {
    u64 d[12];
} Type1;

extern void func_01EAE980(void *);
extern void *func_01EAEA48(void *, const void *, s32);
extern void rt_sha1_final(void *ctx, void *out, u32 len);
extern void rt_md5_init(void *arg0);
extern void *func_01EB1C60(void *, const void *, s32);
extern void rt_md5_final(void *, void *);
extern s32 D_0019A488[];
extern s32 D_0019A490[];
extern s32 D_0019A498[];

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
    func_01EB1C60(&sp0, pre_master_secret, 0x30);

    sp60 = sp0;
    p = &sp60;
    func_01EAE980(&spC0);
    func_01EAEA48(&spC0, D_0019A488, 1);
    func_01EAEA48(&spC0, pre_master_secret, 0x30);
    func_01EAEA48(&spC0, first_random, 0x20);
    func_01EAEA48(&spC0, second_random, 0x20);
    rt_sha1_final(&spC0, sp120, 0x14);
    func_01EB1C60(p, sp120, 0x14);
    rt_md5_final(master_secret, p);

    *p = sp0;
    func_01EAE980(&spC0);
    func_01EAEA48(&spC0, D_0019A490, 2);
    func_01EAEA48(&spC0, pre_master_secret, 0x30);
    func_01EAEA48(&spC0, first_random, 0x20);
    func_01EAEA48(&spC0, second_random, 0x20);
    rt_sha1_final(&spC0, sp120, 0x14);
    func_01EB1C60(p, sp120, 0x14);
    rt_md5_final(master_secret + 0x10, p);

    *p = sp0;
    func_01EAE980(&spC0);
    func_01EAEA48(&spC0, D_0019A498, 3);
    func_01EAEA48(&spC0, pre_master_secret, 0x30);
    func_01EAEA48(&spC0, first_random, 0x20);
    func_01EAEA48(&spC0, second_random, 0x20);
    rt_sha1_final(&spC0, sp120, 0x14);
    func_01EB1C60(p, sp120, 0x14);
    rt_md5_final(master_secret + 0x20, p);
}
