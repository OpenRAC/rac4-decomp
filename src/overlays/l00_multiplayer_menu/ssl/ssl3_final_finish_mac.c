/* cflags: @ee29 -O2 -G8 */
#include "common.h"
#include "names/levels.h"

extern s32 ssl3_handshake_mac(void *arg0, s32 arg1, char *arg2, s32 arg3, char *arg4);

/* Writes the two SSL 3 Finished hashes for the sender label back to back. Returns their total
   length, or 0 on failure. */
s32 ssl3_final_finish_mac(void *ssl, s32 md_ctx_1, s32 md_ctx_2, char *sender, s32 sender_len, char *out) {
    s32 n;
    s32 m;

    n = ssl3_handshake_mac(ssl, md_ctx_1, sender, sender_len, out);
    if (n != 0) {
        m = ssl3_handshake_mac(ssl, md_ctx_2, sender, sender_len, out + n);
        if (m != 0) {
            return n + m;
        }
    }
    return 0;
}
