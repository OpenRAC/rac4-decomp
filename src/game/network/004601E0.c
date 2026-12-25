#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

s32 net_config_init();
extern u8 D_001723C4_[];
#define D_001723C4 (D_001723C4_[0])

/* Initializes the network configuration when networking is enabled. Returns 1. */
s32 func_004601E0(void) {
    if (network_enabled != 0) {
        net_config_init();
    }
    return 1;
}
