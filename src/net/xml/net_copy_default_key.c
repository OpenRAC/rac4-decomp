/* cflags: @ee296 -O2 -G0 -fno-schedule-insns */
#include "common.h"
#include "names/net.h"

typedef struct {
    u8 bytes[0x40];
} ConfigBlock;

extern ConfigBlock D_0016AC28;

/* Copy the fixed 64-byte configuration block to out. Returns 0, or -1 without an out. */
s32 net_copy_default_key(ConfigBlock *out) {
    if (out != 0) {
        *out = D_0016AC28;
        return 0;
    }
    return -1;
}
