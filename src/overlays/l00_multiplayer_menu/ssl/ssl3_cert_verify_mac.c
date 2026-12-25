#include "common.h"
#include "names/levels.h"

// Call `ssl3_handshake_mac`(arg0, arg1, 0, 0, arg2).

extern void ssl3_handshake_mac(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

/* Writes the CertificateVerify hash (no sender label) and returns its length. */
void ssl3_cert_verify_mac(s32 ssl, s32 md_ctx, s32 out) {
    ssl3_handshake_mac(ssl, md_ctx, 0, 0, out);
}
