/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from rac3-decomp's func_L39_004C27E0 (src/levels/39_multiplayer_menu/L39_004C2588.c at fbb91ce4), with this game's names and offsets. */
#include "common.h"
#include "names/game.h"
#include "names/levels.h"

/* ssl3_ctrl (OpenSSL 0.9.x s3_lib.c), as DNAS trimmed it */
typedef struct {
    s64 flags;
    u8 pad8[0x118 - 0x8];
    s32 total_renegotiations;
    s32 num_renegotiations;
} Ssl3State;
typedef struct {
    u8 pad0[0x54];
    Ssl3State *s3;
    u8 pad58[0x88 - 0x58];
    void *certs;
} SslConnection;

extern void *sk_new(void *);
extern s32 sk_push(void *, void *);
extern void vif_copy_buffer_256(void *);
extern void ssl_dispatch_cert_free(void *);
extern void sk_pop_free(void *, void (*)(void *));

/* Handles SSLv3 connection control commands: reads or resets the renegotiation counters, reads
   the flags, and adds a certificate to, or frees, the connection's extra certificate list.
   Returns the value asked for, or 1 on success. */
s32 ssl3_ctrl(SslConnection *ssl, s32 cmd, s32 larg, void *parg) {
    s32 ret = 0;

    switch (cmd) {
    case 7:
        break;
    case 8:
        ret = ssl->s3->num_renegotiations;
        break;
    case 9:
        ret = ssl->s3->num_renegotiations;
        ssl->s3->num_renegotiations = 0;
        break;
    case 10:
        ret = ssl->s3->total_renegotiations;
        break;
    case 11:
        ret = (s32)ssl->s3->flags;
        break;
    case 17:
        if (ssl->certs == 0 && (ssl->certs = sk_new(0)) == 0) {
            return 0;
        }
        if (sk_push(ssl->certs, parg) > 0) {
            vif_copy_buffer_256(parg);
            ret = 1;
        }
        break;
    case 18:
        if (ssl->certs != 0) {
            sk_pop_free(ssl->certs, ssl_dispatch_cert_free);
            ssl->certs = 0;
        }
        ret = 1;
        break;
    }
    return ret;
}
