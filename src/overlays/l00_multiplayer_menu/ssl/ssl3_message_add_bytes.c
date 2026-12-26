#include "common.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x18];
    s32 state;
    u8 pad1C[0x40 - 0x1C];
    s32 total;
} Transfer;

/* The end of a step: adds its bytes to the total, or returns its error. */
s32 ssl3_message_add_bytes(Transfer *transfer, s32 bytes) {
    transfer->state = 3;
    if (bytes >= 0) {
        transfer->total += bytes;
        return 0;
    }
    return bytes;
}
