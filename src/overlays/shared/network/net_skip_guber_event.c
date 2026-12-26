#include "common.h"
#include "names/levels.h"

// Extracts and transforms bits from word
s32 net_skip_guber_event(void *unused0, void *unused1, void *unused2, u32 *arg3) {
    return (((*arg3) >> 4) & 0x3F) + 0xC;
}
