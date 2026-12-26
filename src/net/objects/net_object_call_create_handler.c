/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { char _p0[8]; u8 type_index; } ObjectHeader;
typedef void (*H)(u32, s32);
extern H *net_object_create_handlers;
ObjectHeader *net_object_get(s32);
/* Calls the first per-type handler for the object, if any, with the client index and object id. */
void net_object_call_create_handler(u32 client_index, s32 id) {
    ObjectHeader *object;
    H handler;
    if (client_index >= 0x100) {
        return;
    }
    object = net_object_get(id);
    if (object == 0) {
        return;
    }
    handler = net_object_create_handlers[object->type_index];
    if (handler == 0) {
        return;
    }
    handler(client_index, id);
}
