/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void libc_memset(void *, s32, s32);
extern void libc_strcat(u8 *, u8 *);
extern s32 libc_strlen(u8 *);
extern s8 *string_to_lower(s8 *arg0);
extern void md5_init(void *arg0);
extern void md5_update(void *, s32, u64);
extern void md5_finish(void *, void *);
extern void digest_to_hex_string(void *, s32);
extern void assert_fail(const char *, s32);
extern u8 str_chttp_cpp[];
extern u8 http_digest_empty_string;

typedef struct {
    u8 rec[0x70];
    u8 s70[0x10];
    u8 a80;
    u8 b81[0x100];
    u8 pad181[0xF];
    u8 c190;
    u8 d191[0x100];
} DigestBuffers;

/* Lowercases two strings of up to 256 characters, hashes them with a third one and writes the
   digest as text to `out`. Probably the credentials hash. */
void http_digest_hash_credentials(s32 unused, s32 name, s32 realm, s32 secret, s32 out)
{
    DigestBuffers L;
    s32 temp_s0_2;
    s32 temp_s1;
    u8 temp_s0;

    md5_init(L.rec);
    temp_s0 = http_digest_empty_string;
    L.a80 = temp_s0;
    libc_memset(L.b81, 0, 0x100);
    L.c190 = temp_s0;
    libc_memset(L.d191, 0, 0x100);
    if (libc_strlen((u8 *)name) >= 0x101U) {
        assert_fail((const char *)str_chttp_cpp, 0x1D6);
    }
    libc_strcat(&L.a80, (u8 *)name);
    if (libc_strlen((u8 *)realm) >= 0x101U) {
        assert_fail((const char *)str_chttp_cpp, 0x1D8);
    }
    libc_strcat(&L.c190, (u8 *)realm);
    temp_s0_2 = (s32)string_to_lower((s8 *)&L.a80);
    temp_s1 = (s32)string_to_lower((s8 *)&L.c190);
    md5_update(L.rec, temp_s0_2, (u64)(u32)libc_strlen((u8 *)temp_s0_2));
    md5_update(L.rec, temp_s1, (u64)(u32)libc_strlen((u8 *)temp_s1));
    md5_update(L.rec, secret, (u64)(u32)libc_strlen((u8 *)secret));
    md5_finish(L.rec, L.s70);
    digest_to_hex_string(L.s70, out);
}
