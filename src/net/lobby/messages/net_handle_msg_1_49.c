#include "common.h"
#include "names/net.h"

/* Handler for message 0x49 of class 1: ignores it and returns its size, 24 bytes. */
s32 net_handle_msg_1_49(void) {
    return 24;
}
