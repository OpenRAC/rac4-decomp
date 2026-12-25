#include "common.h"
#include "names/net.h"

/* Handler for message 0x07 of class 4: ignores it and returns its size, 56 bytes. */
s32 net_handle_msg_4_07(void) {
    return 56;
}
