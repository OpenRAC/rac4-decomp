/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/net.h"

extern u8 *web_get_host(void);

/* Builds a request from the object's fields and passes it to the transfer device. */
void net_download_start_request(u8 *download) {
    u8 request[0x1C] __attribute__((aligned(16)));
    u8 *device;

    *(u8 **)(request) = (download + 0x4);
    *(u8 **)(request + 0x4) = (download + 0x8BD4);
    *(s32 *)(request + 0x10) = 2;
    *(u8 **)(request + 0x18) = *(u8 **)(download + 0x8B8C);
    *(u8 **)(request + 0x14) = *(u8 **)(download + 0x8B88);
    *(s32 *)(request + 0x8) = 0;
    *(s32 *)(request + 0xC) = 0;
    device = web_get_host();
    ((void (*)(u8 *, u8 *))*(s32 *)(*(u8 **)(device + 0x10) + 0x30))(device, request);
}
