/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* Ported from rac3-decomp's func_L39_004CC728 (src/levels/39_multiplayer_menu/L39_004CC440.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/levels.h"

typedef struct Tls1NewView Tls1NewView;
typedef struct { u8 pad[8]; void (*clear)(Tls1NewView *); } Tls1NewView2;
struct Tls1NewView { u8 pad[8]; Tls1NewView2 *vt; };

extern s32 ssl3_new(Tls1NewView *);

/* Allocate SSLv3 record state and apply the TLS reset method to ssl. Return 1 on
 * success or zero. */
s32 func_L00_00508528(Tls1NewView *ssl) {
    if (ssl3_new(ssl) == 0) {
        return 0;
    }
    ssl->vt->clear(ssl);
    return 1;
}
