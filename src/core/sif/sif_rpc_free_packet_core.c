/* cflags: -G0 */
#include "common.h"
#include "names/core.h"

/* Releases an RPC packet: clears its sequence number and in-use bit. */
void sif_rpc_free_packet_core(u8 *packet) {
    *(s32 *)(packet + 0x18) = 0;
    *(u32 *)(packet + 0x10) &= 0xFFFFFFFEU;
}
