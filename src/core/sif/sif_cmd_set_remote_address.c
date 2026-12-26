#include "common.h"
#include "names/core.h"

/* SIF command handler that records the other processor's receive buffer address from the packet. */
void sif_cmd_set_remote_address(u8 *packet, u8 *data) {
    *(s32 *)(data + 8) = *(s32 *)(packet + 0x10);
}
