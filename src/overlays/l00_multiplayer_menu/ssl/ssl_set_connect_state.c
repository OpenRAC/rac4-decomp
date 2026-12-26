/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004C4BD0). */
typedef struct Type2 {
    char _p0[0x20];
    void (*handshake_func)(void);
    s32 is_server;
    s32 _p28;
    s32 shutdown;
    s32 state;
} Type2;

extern void D_004FFAC0(void);
extern s32 SSL_clear(Type2 *, s32);

/* Makes the connection a client: sets the connect handshake function and initial state, clears
   shutdown flags and resets the cipher contexts. */
void ssl_set_connect_state(Type2 *ssl) {
    ssl->state = 0x5000;
    ssl->handshake_func = D_004FFAC0;
    ssl->is_server = 0;
    ssl->shutdown = 0;
    SSL_clear(ssl, 0);
}
