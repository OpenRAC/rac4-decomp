/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct ClientMask ClientMask;
struct ClientMask {
    u32 bits[8];
    s32 first_client;
    s32 end_client;
};

/* Reads the bit for a client slot from a 256-bit mask with a slot range. Returns 0, or 0x17 for
   a null mask or a slot out of range. */
s32 dme_mask_test(ClientMask *mask, s32 client, s32 *out) {
    u32 i;

    if (mask == NULL) {
        return 0x17;
    }
    if (client < mask->first_client || client >= mask->end_client) {
        return 0x17;
    }
    i = client - mask->first_client;
    *out = (mask->bits[i >> 5] & (1 << (i & 0x1F))) != 0;
    return 0;
}
