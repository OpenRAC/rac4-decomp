/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { u8 f0[0x38]; s32 keep_alive_enabled; s32 pending; } Type1;
/* Enables the object when its state permits it. */
s32 net_address_query_enable_keep_alive(Type1 *arg0) {
    if (arg0 == NULL) return 2;
    if (arg0->pending != 0) return 0xD6DA;
    arg0->keep_alive_enabled = 1;
    return 0;
}
