/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void *net_scratch_block;
extern void (*net_schema_free_callback)(void *);
/* Frees the block from `net_get_scratch` if there is one. */
void net_free_scratch(void) {
    if (net_scratch_block != 0) {
        net_schema_free_callback(net_scratch_block);
        net_scratch_block = 0;
    }
}
