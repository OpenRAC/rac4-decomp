/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { char _p0[8]; u8 type_index; } Node;
typedef struct { char _p0[0xFC]; u32 max_fields; } Ctx;
typedef void (*Handler)(s32, s32, u32);
extern Ctx *net_object_context;
extern Handler *net_object_owner_handlers;
extern Node *net_object_get(s32);
/* Calls the per-type handler for one field of an object, if any. The field number must be in
   range, or -1 or -2. */
void net_object_call_owner_handler(s32 client_index, s32 id, u32 field) {
    if (field < net_object_context->max_fields || field == (u32)-2 || field == (u32)-1) {
        Node *object = net_object_get(id);
        if (object != 0) {
            Handler handler = net_object_owner_handlers[object->type_index];
            if (handler != 0) {
                handler(client_index, id, field);
            }
        }
    }
}
