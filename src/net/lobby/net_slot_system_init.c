/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { s32 f0; s32 f4; } Pair;
typedef struct { s32 w[5]; } Blk;
extern Pair net_slot_kind_handler_indices;
extern Pair D_001B7910;
extern Blk net_slot_kind_handlers;
extern void *libc_memset(void *, s32, u32);
extern s32 net_get_scratch(void);
extern s32 net_slot_install_message_handler(void);
/* Zeroes the slot system's globals, gets the scratch buffer and installs the message handler. */
s32 net_slot_system_init(void) {
    libc_memset(&net_slot_kind_handler_indices, 0, sizeof(Pair));
    net_slot_kind_handler_indices.f0 = 0;
    net_slot_kind_handler_indices.f4 = 0;
    libc_memset(&D_001B7910, 0, sizeof(Pair));
    D_001B7910.f0 = net_get_scratch();
    D_001B7910.f4 = net_get_scratch();
    libc_memset(&net_slot_kind_handlers, 0, sizeof(Blk));
    return net_slot_install_message_handler();
}
