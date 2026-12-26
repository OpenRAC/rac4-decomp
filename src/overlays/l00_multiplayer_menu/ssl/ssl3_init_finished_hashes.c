/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_004C23A0 (src/levels/39_multiplayer_menu/L39_004C1F40.c, GPL-3.0), the same code in both games. */

extern void evp_digest_init(void *, s32);
typedef struct Ssl3State { u8 _00[0xF8]; s32 first_digest; s32 second_digest; } Ssl3State;
typedef struct SslContext { u8 _00[0x104]; s32 f104; s32 f108; } SslContext;
typedef struct SslConnection { u8 _00[0x54]; Ssl3State *pA; u8 _58[0xDC - 0x58]; SslContext *pB; } SslConnection;
/* Initializes the two running handshake digests with the context's digest types. Returns 0 if
   either fails. */
s32 ssl3_init_finished_hashes(SslConnection *ssl) {
    if (((s32 (*)(s32, s32))evp_digest_init)(ssl->pA->first_digest, ssl->pB->f104) == 0) {
        return 0;
    }
    return ((s32 (*)(s32, s32))evp_digest_init)(ssl->pA->second_digest, ssl->pB->f108) != 0;
}
