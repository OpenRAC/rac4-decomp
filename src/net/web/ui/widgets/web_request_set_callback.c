#include "common.h"
#include "names/net.h"

/* Clears +0x104 and stores the value at +0x11C. */
void web_request_set_callback(u8 *a0, s32 a1) {
    *(s32 *)(a0 + 0x104) = 0;
    *(s32 *)(a0 + 0x11C) = a1;
}
