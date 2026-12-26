/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division */
/* Ported from rac3-decomp's func_L39_004C24A8 (src/levels/39_multiplayer_menu/L39_004C24A8.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0xB8];
    s32 remaining;
} Ssl3PendingView;
typedef struct {
    u8 pad0[0x38];
    s32 read_state;
    u8 pad3C[0x18];
    Ssl3PendingView *ssl3;
} Ssl3PendingView2;

/* Return buffered plaintext bytes for ssl or zero while reading a record body. */
s32 ssl3_pending(Ssl3PendingView2 *ssl) {
    if (ssl->read_state != 0xF1) {
        return ssl->ssl3->remaining;
    }
    return 0;
}
