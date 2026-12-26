/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { u16 *ids; u32 byte_size; } SchemaIdList;
extern u32 net_ids_to_mask(void *, u16 *, u16);
// Builds a mask from the halfwords described by the input record.
u32 net_schema_make_id_mask(void *arg0, SchemaIdList *arg1) {
    return net_ids_to_mask(arg0, arg1->ids, (u16)(arg1->byte_size >> 1));
}
