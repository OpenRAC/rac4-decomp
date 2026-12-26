/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/net.h"

s32 net_session_install_api();

/* Installs the entry point table twice and returns 0. */
s32 net_session_register_api(void) {
    net_session_install_api();
    net_session_install_api();
    return 0;
}
