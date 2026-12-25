/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

void libc_assert_fail(void *, s32, void *);
s32 cert_list_add(s32);
s32 cert_create(s32, s32, s32, s32);
void cert_destroy(s32);
s32 cert_parse(s32, s32, s32);
s32 cert_verify_chain(s32);
extern s32 D_0016A934[];
extern s32 D_0016A938[];
extern s32 D_00199F28[];
extern s32 D_00199F70[];

/* Parses a certificate and adds it to the trusted list. Returns 0, -7 if it does not parse, or
   -6 if it cannot be added. */
s32 ssl_add_trusted_certificate(s32 data, s32 length, s32 arg2) {
    s32 temp_s0;
    s32 certificate;

    certificate = cert_create(0x80, D_0016A934[0], D_0016A938[0], arg2);
    if (cert_parse(certificate, data, length) != length) {
        cert_destroy(certificate);
        return -7;
    }
    temp_s0 = cert_verify_chain(certificate);
    if (cert_list_add(certificate) == 0) {
        cert_destroy(certificate);
        return -6;
    }
    if (temp_s0 != 0xD4) {
        libc_assert_fail(D_00199F28, 0xDF, D_00199F70);
    }
    return 0;
}
