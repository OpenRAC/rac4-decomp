/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { char _p0[0xF8]; u32 fF8; char _pfc[0x5C]; s32 *f158, *f15C, *f160; } Ctx;
extern Ctx *net_object_context;
/* Sets the three callbacks of object class `class_index`. Returns 0x17 when `class_index` is out of range. */
s32 net_class_set_callbacks(u32 class_index, s32 a, s32 b, s32 c) {
    if (class_index >= net_object_context->fF8) {
        return 0x17;
    }
    net_object_context->f158[class_index] = a;
    net_object_context->f15C[class_index] = b;
    net_object_context->f160[class_index] = c;
    return 0;
}
