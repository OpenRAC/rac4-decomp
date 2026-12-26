#include "common.h"
#include "names/net.h"

/* Returns the half-word at +0x116. */
u16 web_request_get_image_height(void *arg0) {
    return *(u16 *)((u8 *)arg0 + 278);
}
