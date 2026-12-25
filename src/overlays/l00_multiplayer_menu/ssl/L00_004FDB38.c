/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/core.h"
/* C adapted from rac3-decomp func_L39_004C1D38 */

extern void *libc_memset(void *, s32, s32);

typedef struct {
    u8 pad00[0x4];
    s32 f04;
    u8 pad08[0x28];
    void *f30;
    void *f34;
    u8 pad38[0x10];
    s32 f48;
    u8 pad4C[0x130 - 0x4C];
} Type1;

typedef struct {
    s32 f00;
    u8 pad04[0x44];
    void *f48;
    u32 f4C;
    Type1 *f50;
} Type2;

/* Reset the connection state while preserving its buffers. */
void func_L00_004FDB38(void *arg) {
    Type2 *connection = arg;
    Type1 *state;
    void *readBuffer, *writeBuffer;

    state = connection->f50;
    readBuffer = state->f30;
    writeBuffer = state->f34;
    libc_memset(state, 0, sizeof(*state));
    state->f30 = readBuffer;
    state->f34 = writeBuffer;
    state->f04 = 1;
    connection->f48 = state->f30;
    connection->f00 = 2;
    connection->f4C = 0;
    connection->f50->f48 = 0;
}
