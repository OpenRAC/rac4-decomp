#include "common.h"
#include "names/net.h"

/* Handler for message 0x4F of class 1: ignores it and returns its size, 28 bytes. */
s32 net_handle_msg_1_4f(void) {
    return 28;
}
