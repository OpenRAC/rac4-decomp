#include "common.h"
#include "names/net.h"

/* Handler for message 0xA8 of class 1: ignores it and returns its size, 508 bytes. */
s32 net_handle_msg_1_a8(void) {
    return 508;
}
