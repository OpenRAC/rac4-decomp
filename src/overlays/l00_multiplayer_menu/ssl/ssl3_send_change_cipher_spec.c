#include "common.h"
#include "names/levels.h"

// When in state arg1, flag the buffer, set +0x40, move to state state_b and clear +0x44; then call `ssl3_do_write`(arg0, 0x14).

typedef struct MessageBuffer {
    char _p0[0x4];
    u8 *f4;
} MessageBuffer;

typedef struct SslConnection {
    char _p0[0x30];
    s32 state;
    char _p34[0x3C - 0x34];
    MessageBuffer *f3C;
    s32 init_num;
    s32 f44;
} SslConnection;

extern s32 ssl3_do_write(SslConnection *arg0, s32 arg1);

/* In state A, builds the one-byte ChangeCipherSpec record and moves to state B; then writes it. */
s32 ssl3_send_change_cipher_spec(SslConnection *ssl, s32 state_a, s32 state_b) {
    if (ssl->state == state_a) {
        *ssl->f3C->f4 = 1;
        ssl->init_num = 1;
        ssl->state = state_b;
        ssl->f44 = 0;
    }
    return ssl3_do_write(ssl, 0x14);
}
