/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/resident_data.h"

typedef struct { char _p0[8]; u8 f8; } E;
typedef void (*H)(u32, s32);
extern H *net_object_destroy_handlers;
E *func_01EC98E8(s32);
/* Calls the removal handler for the object's type, if any. */
void func_01EC9C40(u32 client_index, s32 id) {
    E *object;
    H handler;
    if (client_index >= 0x100) {
        return;
    }
    object = func_01EC98E8(id);
    if (object == 0) {
        return;
    }
    handler = net_object_destroy_handlers[object->f8];
    if (handler == 0) {
        return;
    }
    handler(client_index, id);
}
