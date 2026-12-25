/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* Ported from rac3-decomp's func_L39_004CC778 (src/levels/39_multiplayer_menu/L39_004CC440.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/levels.h"

/* OpenSSL t1_lib.c's tls1_clear: ssl3_clear(s), then s->version = TLS1_VERSION */
typedef struct Tls1ClearView {
    s32 version;
} Tls1ClearView;

extern void ssl3_clear(Tls1ClearView *);

/* Clear the shared record state of ssl and restore the TLS 1.0 version. */
void func_L00_00508578(Tls1ClearView *ssl) {
    ssl3_clear(ssl);
    ssl->version = 0x301;
}
