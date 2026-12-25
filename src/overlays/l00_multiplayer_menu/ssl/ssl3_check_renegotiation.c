/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from rac3 func_L39_004C31D8 (L39); names from relocations vs retail. */
#include "common.h"
#include "names/levels.h"


extern s32 SSL_state();

/* Starts a requested renegotiation once no data is buffered and no handshake is running, setting
   the state to 0x3004. Returns 1 if it did. */
s32 ssl3_check_renegotiation(u8 *ssl) {
    s32 ret = 0;

    if (*(s32 *)(*(u8 **)(ssl + 0x54) + 0x114) != 0) {
        u8 *s3 = *(u8 **)(ssl + 0x54);
        if (*(s32 *)(s3 + 0x8C) == 0 && *(s32 *)(s3 + 0xA4) == 0 && !(SSL_state() & 0x3000)) {
            *(s32 *)(ssl + 0x30) = 0x3004;
            ret = 1;
            *(s32 *)(*(u8 **)(ssl + 0x54) + 0x114) = 0;
            *(s32 *)(*(u8 **)(ssl + 0x54) + 0x11C) += 1;
            *(s32 *)(*(u8 **)(ssl + 0x54) + 0x118) += 1;
        }
    }
    return ret;
}
