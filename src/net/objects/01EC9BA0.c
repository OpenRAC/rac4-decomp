/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/resident_data.h"

typedef struct { char _p0[8]; u8 f8; } Node;
typedef struct { char _p0[0xFC]; u32 fFC; } Ctx;
typedef void (*Handler)(s32, s32, u32);
extern Ctx *net_object_context;
extern Handler *D_001B73B4;
extern Node *func_01EC98E8(s32);
/* Calls the per-type handler for one field of an object, if any. The field number must be in
   range, or -1 or -2. */
void func_01EC9BA0(s32 client_index, s32 id, u32 field) {
    if (field < net_object_context->fFC || field == (u32)-2 || field == (u32)-1) {
        Node *object = func_01EC98E8(id);
        if (object != 0) {
            Handler handler = D_001B73B4[object->f8];
            if (handler != 0) {
                handler(client_index, id, field);
            }
        }
    }
}
