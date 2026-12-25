/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004C4BD0). */
typedef struct Type2 {
    char _p0[0x20];
    void (*f20)(void);
    s32 f24;
    s32 _p28;
    s32 f2C;
    s32 f30;
} Type2;

extern void D_004FFAC0(void);
extern s32 func_L00_004FF4A8(Type2 *, s32);

/* Makes the connection a client: sets the connect handshake function and initial state, clears
   shutdown flags and resets the cipher contexts. */
void ssl_set_connect_state(Type2 *ssl) {
    ssl->f30 = 0x5000;
    ssl->f20 = D_004FFAC0;
    ssl->f24 = 0;
    ssl->f2C = 0;
    func_L00_004FF4A8(ssl, 0);
}
