/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u8 *net_object_context;
extern s32 *net_object_table;

/* Returns the object with this id from the table, or 0 when the id is out of range. */
s32 net_object_get(u32 id) {
    if (id < *(u32 *)(net_object_context + 0x100)) {
        return net_object_table[id];
    }
    return 0;
}
