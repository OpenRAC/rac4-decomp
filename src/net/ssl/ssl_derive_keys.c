/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

/* Copies a 0x60-byte hash context by struct assignment and runs the keyed hash rounds for record types 3 and 4; other types assert. */
typedef struct {
    u64 w[12];
} Ctx60;

extern void libc_assert_fail(char *file, s32 line, char *expr);
extern void func_01EAE980(void *);
extern void *func_01EAEA48(void *, const void *, s32);
extern void rt_sha1_final(u8 *ctx, u8 *out, u32 len);
extern void rt_md5_init(s32 *arg0);
extern void *func_01EB1C60(void *, const void *, s32);
extern void rt_md5_final(void *, void *);
extern u8 D_0019A488[];
extern u8 D_0019A490[];
extern u8 D_0019A498[];
extern u8 D_0019A4A0[];
extern char D_0019A4A8[];
extern char D_0019A4F8[];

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
        func_01EB1C60(&base, link + 0xE0, 0x30);
        work = base;
        w = &work;
        func_01EAE980(&hc);
        func_01EAEA48(&hc, D_0019A488, 1);
        func_01EAEA48(&hc, link + 0xE0, 0x30);
        func_01EAEA48(&hc, link + 0x90, 0x20);
        func_01EAEA48(&hc, link + 0x70, 0x20);
        rt_sha1_final((u8 *)&hc, dig, 0x14);
        func_01EB1C60(w, dig, 0x14);
        rt_md5_final(link + 0x110, w);
        *w = base;
        func_01EAE980(&hc);
        func_01EAEA48(&hc, D_0019A490, 2);
        func_01EAEA48(&hc, link + 0xE0, 0x30);
        func_01EAEA48(&hc, link + 0x90, 0x20);
        func_01EAEA48(&hc, link + 0x70, 0x20);
        rt_sha1_final((u8 *)&hc, dig, 0x14);
        func_01EB1C60(w, dig, 0x14);
        rt_md5_final(link + 0x120, w);
        *w = base;
        func_01EAE980(&hc);
        func_01EAEA48(&hc, D_0019A498, 3);
        func_01EAEA48(&hc, link + 0xE0, 0x30);
        func_01EAEA48(&hc, link + 0x90, 0x20);
        func_01EAEA48(&hc, link + 0x70, 0x20);
        rt_sha1_final((u8 *)&hc, dig, 0x14);
        func_01EB1C60(w, dig, 0x14);
    }

    if (*(s32 *)(link + 4) == 4) {
        w4 = &work;
        rt_md5_final(link + 0x130, w4);
        *w4 = base;
        func_01EAE980(&hc);
        func_01EAEA48(&hc, D_0019A4A0, 4);
        func_01EAEA48(&hc, link + 0xE0, 0x30);
        func_01EAEA48(&hc, link + 0x90, 0x20);
        func_01EAEA48(&hc, link + 0x70, 0x20);
        rt_sha1_final((u8 *)&hc, dig, 0x14);
        func_01EB1C60(w4, dig, 0x14);
        rt_md5_final(link + 0x140, w4);
    } else if (*(s32 *)(link + 4) == 3) {
        rt_md5_final(tmp, &work);
        rt_md5_init((s32 *)&work);
        func_01EB1C60(&work, tmp, 5);
        func_01EB1C60(&work, link + 0x70, 0x20);
        func_01EB1C60(&work, link + 0x90, 0x20);
        rt_md5_final(link + 0x130, &work);
        rt_md5_init((s32 *)&work);
        func_01EB1C60(&work, tmp + 5, 5);
        func_01EB1C60(&work, link + 0x90, 0x20);
        func_01EB1C60(&work, link + 0x70, 0x20);
        rt_md5_final(link + 0x140, &work);
    } else {
        libc_assert_fail(D_0019A4A8, 0x130, D_0019A4F8);
    }
}
