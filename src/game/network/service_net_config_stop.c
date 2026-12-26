#include "common.h"
#include "names/game.h"
#include "names/net.h"
#include "names/resident_data.h"

s32 net_config_shutdown();
extern u8 network_enabled_view[];
#define D_001723C4 (D_001723C4_[0])

/* Shuts the network configuration down when networking is enabled. Returns 1. */
s32 service_net_config_stop(void) {
    if (network_enabled != 0) {
        net_config_shutdown();
    }
    return 1;
}
