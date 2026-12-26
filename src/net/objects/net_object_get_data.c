/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

s32 dme_map_transport_error(s32);
s32 dme_lock();
s32 dme_unlock();
s32 net_object_get(s32);

/* Under the library lock, returns through the first argument a pointer to the data of the object
   with this id (8 bytes in), or 0 when there is none. */
s32 net_object_get_data(s32 *out, s32 id) {
    s32 object;
    s32 result;

    result = 0x17;
    if (out != NULL) {
        *out = 0;
        result = dme_map_transport_error(dme_lock());
        if (result == 0) {
            object = net_object_get(id);
            if (object != 0) {
                *out = object + 8;
            }
            result = dme_map_transport_error(dme_unlock());
        }
    }
    return result;
}
