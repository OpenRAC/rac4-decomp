/* cflags: -G0 */
#include "common.h"
#include "names/core.h"

/* SIF command handler that sets one software register: the packet holds the register number and
   its value. */
void sif_cmd_set_sreg(u8 *packet, u8 *data) {
    (*(s32 **)(data + 0x1C))[*(s32 *)(packet + 0x10)] = *(s32 *)(packet + 0x14);
}
