#include "common.h"
#include "names/levels.h"

// Extract and offset a field
s32 guber_event_get_send_size(u32 *arg0) {
    return ((*arg0 >> 4) & 0x3F) + 0xC;
}
