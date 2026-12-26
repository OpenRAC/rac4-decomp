#include "common.h"
#include "names/net.h"

/* Reply handler that does nothing but return 448, probably the size of its message. */
s32 net_handle_msg_4_16(void) {
    return 448;
}
