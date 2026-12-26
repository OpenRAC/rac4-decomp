#include "common.h"
#include "names/net.h"

/* Reply handler that does nothing but return 60, probably the size of its message. */
s32 net_handle_msg_1_28(void) {
    return 60;
}
