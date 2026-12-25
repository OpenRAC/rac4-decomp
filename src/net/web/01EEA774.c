/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern void libc_memset(void *, s32, s32);
extern void func_0011A5D0(u8 *, u8 *);
extern s32 libc_strlen(u8 *);
extern s8 *string_to_lower(s8 *arg0);
extern void md5_init(void *arg0);
extern void md5_update(void *, s32, u64);
extern void md5_finish(void *, void *);
extern void func_01EF2190(void *, s32);
extern void assert_fail(const char *, s32);
extern u8 D_0019B870[];
extern u8 D_0019BA00;

typedef struct {
    u8 rec[0x70];
    u8 s70[0x10];
    u8 a80;
    u8 b81[0x100];
    u8 pad181[0xF];
    u8 c190;
    u8 d191[0x100];
} HashBuffers;

/* Lowercases two strings of up to 256 characters, hashes them with a third one and writes the
   digest as text to `out`. Probably the credentials hash. */
void func_01EEA774(s32 unused, s32 name, s32 realm, s32 secret, s32 out)
{
    HashBuffers L;
    s32 temp_s0_2;
    s32 temp_s1;
    u8 temp_s0;

    md5_init(L.rec);
    temp_s0 = D_0019BA00;
    L.a80 = temp_s0;
    libc_memset(L.b81, 0, 0x100);
    L.c190 = temp_s0;
    libc_memset(L.d191, 0, 0x100);
    if (libc_strlen((u8 *)name) >= 0x101U) {
        assert_fail((const char *)D_0019B870, 0x1D6);
    }
    func_0011A5D0(&L.a80, (u8 *)name);
    if (libc_strlen((u8 *)realm) >= 0x101U) {
        assert_fail((const char *)D_0019B870, 0x1D8);
    }
    func_0011A5D0(&L.c190, (u8 *)realm);
    temp_s0_2 = (s32)string_to_lower((s8 *)&L.a80);
    temp_s1 = (s32)string_to_lower((s8 *)&L.c190);
    md5_update(L.rec, temp_s0_2, (u64)(u32)libc_strlen((u8 *)temp_s0_2));
    md5_update(L.rec, temp_s1, (u64)(u32)libc_strlen((u8 *)temp_s1));
    md5_update(L.rec, secret, (u64)(u32)libc_strlen((u8 *)secret));
    md5_finish(L.rec, L.s70);
    func_01EF2190(L.s70, out);
}
