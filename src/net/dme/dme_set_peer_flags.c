#include "common.h"
#include "names/net.h"

/* For a peer connection, sets the given flag bits at offset 0x450 when the second argument is
   nonzero and clears them otherwise. */
// Sets (ARG1 != 0) or clears the bits of ARG0 in the word at ARG2->0x450, when the
// word at ARG2->0x468 is 2. Each arm re-reads the field, as retail does.
void dme_set_peer_flags(s32 bits, s32 set, u8 *connection) {
    if (connection != NULL && *(s32 *)(connection + 0x468) == 2) {
        if (set != 0) {
            *(s32 *)(connection + 0x450) = *(s32 *)(connection + 0x450) | bits;
            return;
        }
        *(s32 *)(connection + 0x450) = *(s32 *)(connection + 0x450) & ~bits;
    }
}
