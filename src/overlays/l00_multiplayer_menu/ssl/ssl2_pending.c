/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x48];
    s32 cipher_count;
} SslState2;
typedef struct {
    u8 pad0[0x50];
    SslState2 *state;
} Ssl;

/* Return the count at offset 0x48 of the connection's protocol state. */
s32 ssl2_pending(Ssl *ssl) {
    return ssl->state->cipher_count;
}
