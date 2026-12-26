/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 cert_name_compare();
extern s32 libc_memcmp();
extern void libc_assert_fail(char *file, s32 line, char *expr);
extern s32 rt_modular_power_reversed(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern s32 asn1_lookup_oid(void *, u8);
extern char cert_source_file_path[];
extern char str_signature_i_0x00[];
extern char str_oid_oid_unknown[];
extern char str_oid_oid_digest_md2[];
extern char str_oid_oid_digest_md4[];
extern char str_oid_oid_digest_md5[];
extern char str_oid_oid_digest_sha1[];
typedef struct { u8 b[0x100]; } Blk1;

/* Verifies a certificate's signature with the issuer's public key: decrypts it, checks the
   padding and compares the digest. Returns 0, -1 on a mismatch, or 1 when the issuer cannot be
   used. */
s32 cert_verify_signature(u8 *certificate, u8 *issuer) {
    u8 decrypted[0x100];
    s32 a3;
    s32 s1;
    s32 digest_length;
    s32 r;
    u8 *s0;

    digest_length = 0x100;
    if (cert_name_compare(certificate + 0xB8, issuer + 0x68) != 0 || (a3 = *(s32 *)(issuer + 0x20)) == 0 || !(issuer[0x207] & 1)) {
        return 1;
    }

    *(Blk1 *)decrypted = *(Blk1 *)(certificate + 0x208);

    s1 = 2;
    rt_modular_power_reversed((s32)issuer - a3 + 0x208, a3, *(s32 *)(issuer + 0x24), (s32)decrypted - a3 + 0x100, a3);
    while (decrypted[s1] != 0xFF) {
        s1 += 1;
    }
    while (decrypted[s1] == 0xFF) {
        s1 += 1;
    }
    s0 = decrypted + s1;
    if (decrypted[s1] != 0) {
        libc_assert_fail(cert_source_file_path, 0x5C3, str_signature_i_0x00);
    }
    r = asn1_lookup_oid(s0 + 7, decrypted[s1 + 6]);
    if (r == 0) {
        libc_assert_fail(cert_source_file_path, 0x5C5, str_oid_oid_unknown);
    }

    switch (*(u32 *)(certificate + 0x18)) {
    case 1:
        if (r != 0x48) {
            libc_assert_fail(cert_source_file_path, 0x5CC, str_oid_oid_digest_md2);
        }
        digest_length = 0x10;
        break;
    case 2:
        if (r != 0x49) {
            libc_assert_fail(cert_source_file_path, 0x5D0, str_oid_oid_digest_md4);
        }
        digest_length = 0x10;
        break;
    case 3:
        if (r != 0x4A) {
            libc_assert_fail(cert_source_file_path, 0x5D4, str_oid_oid_digest_md5);
        }
        digest_length = 0x10;
        break;
    case 4:
        if (r != 0x4B) {
            libc_assert_fail(cert_source_file_path, 0x5D8, str_oid_oid_digest_sha1);
        }
        digest_length = 0x14;
        break;
    default:
        break;
    }

    r = libc_memcmp((s32)(certificate - digest_length) + 0x68, ((s32)decrypted - digest_length) + 0x100, digest_length);
    return (r == 0) ? 0 : -1;
}
