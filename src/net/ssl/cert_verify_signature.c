/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern s32 cert_name_compare();
extern s32 func_0011A2DC();
extern void libc_assert_fail(char *file, s32 line, char *expr);
extern s32 func_01EAE830(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern s32 asn1_lookup_oid(void *, u8);
extern char D_0019A9A0[];
extern char D_0019AC88[];
extern char D_0019ACA0[];
extern char D_0019ACB8[];
extern char D_0019ACD0[];
extern char D_0019ACE8[];
extern char D_0019AD00[];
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
    func_01EAE830((s32)issuer - a3 + 0x208, a3, *(s32 *)(issuer + 0x24), (s32)decrypted - a3 + 0x100, a3);
    while (decrypted[s1] != 0xFF) {
        s1 += 1;
    }
    while (decrypted[s1] == 0xFF) {
        s1 += 1;
    }
    s0 = decrypted + s1;
    if (decrypted[s1] != 0) {
        libc_assert_fail(D_0019A9A0, 0x5C3, D_0019AC88);
    }
    r = asn1_lookup_oid(s0 + 7, decrypted[s1 + 6]);
    if (r == 0) {
        libc_assert_fail(D_0019A9A0, 0x5C5, D_0019ACA0);
    }

    switch (*(u32 *)(certificate + 0x18)) {
    case 1:
        if (r != 0x48) {
            libc_assert_fail(D_0019A9A0, 0x5CC, D_0019ACB8);
        }
        digest_length = 0x10;
        break;
    case 2:
        if (r != 0x49) {
            libc_assert_fail(D_0019A9A0, 0x5D0, D_0019ACD0);
        }
        digest_length = 0x10;
        break;
    case 3:
        if (r != 0x4A) {
            libc_assert_fail(D_0019A9A0, 0x5D4, D_0019ACE8);
        }
        digest_length = 0x10;
        break;
    case 4:
        if (r != 0x4B) {
            libc_assert_fail(D_0019A9A0, 0x5D8, D_0019AD00);
        }
        digest_length = 0x14;
        break;
    default:
        break;
    }

    r = func_0011A2DC((s32)(certificate - digest_length) + 0x68, ((s32)decrypted - digest_length) + 0x100, digest_length);
    return (r == 0) ? 0 : -1;
}
