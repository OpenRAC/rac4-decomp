#include "common.h"
#include "names/net.h"

/* Sets the half-words at +0x114 and +0x116. */
void web_request_set_image_size(u8 *a0, s16 a1, s16 a2) {
    *(s16 *)(a0 + 0x114) = a1;
    *(s16 *)(a0 + 0x116) = a2;
}
