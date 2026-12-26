/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct Dh { s32 f0; s32 attributes; s32 f8; s32 context; s32 references; s32 flags; } Dh;
extern s32 func_0051ED70(s32 arg0, s32 arg1, s32 *arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
extern s32 crypto_method_init(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

/* Initializes the key method on first use and computes the shared secret. Returns its length, or
   0 on failure. */
s32 dh_compute_key(s32 out, s32 *out_len, s32 peer_length, s32 peer_key, s32 in_len, Dh *dh) {
    s32 length;
    s32 status;

    if (!(dh->flags & 0x100)) {
        dh->flags |= 0x100;
        crypto_method_init(dh->context, dh->f8, dh->attributes, 0, 0);
    }
    status = func_0051ED70(dh->context, out, &length, peer_length, peer_key, in_len, 0);
    if (out_len != 0) {
        *out_len = length;
    }
    return status != 0 ? 0 : length;
}
