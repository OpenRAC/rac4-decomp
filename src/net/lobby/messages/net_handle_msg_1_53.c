#include "common.h"
#include "names/net.h"

/* Handler for message 0x53 of class 1: ignores it and returns its size, 44 bytes. */
s32 net_handle_msg_1_53(void) {
    return 44;
}
