#include "common.h"
#include "names/net.h"

/* Calls `net_download_close` with the object and 0, then `http_connection_release` on the sub-object at +0xB8 with 1. */
extern void http_connection_release(s32, s32);
extern void net_download_close(s32, s32);

/* Releases the object's entries with `net_download_close`, then calls `http_connection_release` on the member at
   +0xB8. */
void net_download_release(s32 arg0) {
    net_download_close(arg0, 0);
    http_connection_release(arg0 + 0xB8, 1);
}
