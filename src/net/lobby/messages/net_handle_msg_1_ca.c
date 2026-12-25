#include "common.h"
#include "names/net.h"

/* Handler for message 0xCA of class 1: ignores it and returns its size, 560 bytes. */
s32 net_handle_msg_1_ca(void) {
    return 560;
}
