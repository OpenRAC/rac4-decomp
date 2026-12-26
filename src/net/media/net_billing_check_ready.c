#include "common.h"
#include "names/net.h"

extern s32 D_1B7648_[];
#define D_1B7648 (D_1B7648_[0])

// Returns 0 when D_1B7648 is nonzero, otherwise -1.
s32 net_billing_check_ready(void) {
    return (D_1B7648 != 0) ? 0 : -1;
}
