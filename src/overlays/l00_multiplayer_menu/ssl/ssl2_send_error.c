/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004C6100). */
typedef struct Ssl {
    u8 pad[0xD4];
    s32 fD4;
    s32 fD8;
} Ssl;

extern void func_L00_00501F20(Ssl *);

/* Queues an SSL 2 error message with the given code and tries to send it, unless one is already
   pending. */
void ssl2_send_error(Ssl *ssl, s32 error_code) {
    if (ssl->fD4 == 0) {
        ssl->fD8 = error_code;
        ssl->fD4 = 3;
        func_L00_00501F20(ssl);
    }
}
