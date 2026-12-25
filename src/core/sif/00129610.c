#include "common.h"

/* SIF command handler that records the other processor's receive buffer address from the packet. */
void func_00129610(u8 *packet, u8 *data) {
    *(s32 *)(data + 8) = *(s32 *)(packet + 0x10);
}
