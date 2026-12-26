/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"
/* C adapted from rac3-decomp func_L39_004C1C60 */

extern void *crypto_malloc(s32);
extern void libc_memset(void *, s32, s32);
extern void ssl2_clear(void *);

typedef struct {
    u8 pad00[0x30];
    void *f30;
    void *f34;
} Ssl2State;

typedef struct {
    u8 pad00[0x50];
    Ssl2State *s2;
} SslConnection;

/* Allocate and initialize the connection state. */
s32 ssl2_new(SslConnection *arg0) {
    Ssl2State *state = crypto_malloc(0x130);
    if (state != 0) {
        libc_memset(state, 0, 0x130);
        state->f30 = 0;
        state->f34 = 0;
        arg0->s2 = state;
        ssl2_clear(arg0);
        return 1;
    }
    return 0;
}
