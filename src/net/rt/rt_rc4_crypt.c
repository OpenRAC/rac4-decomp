/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

/* Encrypts or decrypts len bytes of data in place with the RC4 state at state. */
void rt_rc4_crypt(u8 *state, u8 *data, u32 len) {
    u8 i = state[0x100];
    u8 j = state[0x101];
    u32 n;
    u8 t;
    u8 v;

    for (n = 0; n < len; n++) {
        i = i + 1;
        t = state[i];
        j = j + t;
        v = t + state[j];
        state[i] = v - t;
        state[j] = v - state[j];
        data[n] ^= state[v];
    }
    state[0x100] = i;
    state[0x101] = j;
}
