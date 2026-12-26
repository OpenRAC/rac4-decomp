#include "common.h"
#include "names/net.h"

/* Reply handler that does nothing but return 80, probably the size of its message. */
s32 net_handle_msg_4_0a(void) {
    return 80;
}
