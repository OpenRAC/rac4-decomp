/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/net.h"

s32 net_media_api_install();

/* Installs the media function table. Returns 0. */
s32 net_media_init(void) {
    net_media_api_install();
    return 0;
}
