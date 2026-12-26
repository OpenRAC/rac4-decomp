/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"
/* C adapted from rac3-decomp func_L39_004C1D38 */

extern void *libc_memset(void *, s32, s32);

typedef struct {
    u8 pad00[0x4];
    s32 clear_text;
    u8 pad08[0x28];
    void *read_buffer;
    void *write_buffer;
    u8 pad38[0x10];
    s32 f48;
    u8 pad4C[0x130 - 0x4C];
} Ssl2State;

typedef struct {
    s32 version;
    u8 pad04[0x44];
    void *packet;
    u32 packet_length;
    Ssl2State *s2;
} SslConnection;

/* Reset the connection state while preserving its buffers. */
void ssl2_clear(void *arg) {
    SslConnection *connection = arg;
    Ssl2State *state;
    void *readBuffer, *writeBuffer;

    state = connection->s2;
    readBuffer = state->read_buffer;
    writeBuffer = state->write_buffer;
    libc_memset(state, 0, sizeof(*state));
    state->read_buffer = readBuffer;
    state->write_buffer = writeBuffer;
    state->clear_text = 1;
    connection->packet = state->read_buffer;
    connection->version = 2;
    connection->packet_length = 0;
    connection->s2->f48 = 0;
}
