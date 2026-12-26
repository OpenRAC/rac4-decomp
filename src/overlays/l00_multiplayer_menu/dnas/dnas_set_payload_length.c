/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

s32 dnas_swap_u32_mp_menu(s32);

/* Stores a payload length, byte-swapped to network order, at offset 0x24 of a message header. */
void dnas_set_payload_length(u8 *header, s32 length) {
    *(s32 *)(header + 0x24) = dnas_swap_u32_mp_menu(length);
}
