/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { char _p0[8]; u8 f8; } E;
typedef void (*H)(u32, s32);
extern H *D_001B73B0;
E *func_01EC98E8(s32);
/* Calls the first per-type handler for the object, if any, with the client index and object id. */
void func_01EC9B30(u32 client_index, s32 id) {
    E *object;
    H handler;
    if (client_index >= 0x100) {
        return;
    }
    object = func_01EC98E8(id);
    if (object == 0) {
        return;
    }
    handler = D_001B73B0[object->f8];
    if (handler == 0) {
        return;
    }
    handler(client_index, id);
}
