/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

/* Returns 1 when key is null or its 16 words are all zero, and 0 otherwise. */
s32 dme_key_empty(s32 *key) {
    u32 i;

    if (key != NULL) {
        for (i = 0; i < 0x10; i++) {
            if (*key++ != 0) {
                return 0;
            }
        }
    }
    return 1;
}
