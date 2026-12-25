#include "common.h"
#include "names/net.h"

// Store value into the +0x14 field of the object `dme_find_key_node` returns, when non-null.
void *dme_find_key_node(void);

/* Stores value as the value of the key node of id `id`, if it exists. */
void rt_set_context_client(s32 id, s32 value) {
    u8 *node = (u8 *)dme_find_key_node();

    if (node != NULL) {
        *(s32 *)(node + 0x14) = value;
    }
}
