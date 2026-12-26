/* cflags: -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/net.h"

extern s32 D_0016E548;

void rtcomm_sock_set_send_buffer_size_pal(s32 arg0) {
    D_0016E548 = arg0;
}
