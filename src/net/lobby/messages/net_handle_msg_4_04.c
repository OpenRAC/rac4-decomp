#include "common.h"
#include "names/net.h"

/* Handler for message 0x04 of class 4: ignores it and returns its size, 824 bytes. */
s32 net_handle_msg_4_04(void) {
    return 824;
}
