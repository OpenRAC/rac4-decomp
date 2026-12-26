/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { char _p0[0x108]; u32 f108; char _p10C[0x10]; u32 f11C; char _p120[0x50]; s32 *f170; s32 *f174; s32 *f178; } Ctx;
extern Ctx *net_object_context;
/* Registers a set of three handlers and stores its index through `out_index`. Returns 0x16 when the
   table is full. */
s32 net_register_handler_set(s32 *out_index, s32 a, s32 b, s32 c) {
    if (net_object_context->f11C >= net_object_context->f108) {
        return 0x16;
    }
    if (out_index == 0) {
        return 0x17;
    }
    *out_index = -1;
    net_object_context->f170[net_object_context->f11C] = a;
    net_object_context->f174[net_object_context->f11C] = b;
    net_object_context->f178[net_object_context->f11C] = c;
    *out_index = net_object_context->f11C;
    net_object_context->f11C++;
    return 0;
}
