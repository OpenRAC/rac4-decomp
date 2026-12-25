/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { u8 S[256]; u8 i; u8 j; } Rc4State;
/* Sets up an RC4 state from a key of key_len bytes. */
void rt_rc4_init(Rc4State *state, u8 *key, u32 key_len) {
    u32 n;
    u8 j;
    u8 k;
    u8 t;
    for (n = 0; n < 256; n++) {
        state->S[n] = n;
    }
    state->i = 0;
    state->j = 0;
    k = 0;
    j = 0;
    for (n = 0; n < 256; n++) {
        t = state->S[n];
        j += t + key[k];
        state->S[n] = state->S[j];
        state->S[j] = t;
        k = (k + 1) % key_len;
    }
}
