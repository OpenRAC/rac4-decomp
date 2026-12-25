#include "common.h"

// Sets the flag at offset 0x18 of entry peer_index (0x50-byte entries) in the table at offset 0x184 to 1.
s32 func_01EBA420(u8 *session, s32 peer_index) {
    s32 i;
    s32 off;
    u8 *peer;

    i = peer_index & 0xFFFF;
    off = ((i << 2) + i) << 4;
    peer = (u8 *)(off + *(s32 *)(session + 0x184));
    if (*(s32 *)(peer + 0x18) != 1) {
        *(s32 *)(peer + 0x18) = 1;
    }
    return 0;
}
