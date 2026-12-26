/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

extern void evp_digest_update(void *, void *, s32);
typedef struct Ssl3UpdateFinishedHashesView { u8 _00[0xF8]; void *md5_ctx; void *sha1_ctx; } Ssl3UpdateFinishedHashesView;
typedef struct Ssl3UpdateFinishedHashesView2 { u8 _00[0x54]; Ssl3UpdateFinishedHashesView *ssl3; } Ssl3UpdateFinishedHashesView2;

/* Include length bytes from data in both handshake digests for ssl. */
void ssl3_update_finished_digests(Ssl3UpdateFinishedHashesView2 *ssl, void *data, u32 length) {
    evp_digest_update(ssl->ssl3->md5_ctx, data, length);
    evp_digest_update(ssl->ssl3->sha1_ctx, data, length);
}
