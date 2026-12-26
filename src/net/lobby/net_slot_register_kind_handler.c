/* cflags: @ee296 -O2 -G0 */

#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    s32 handler;
    s32 f4;
    s32 schema;
    s32 required_mask;
    s32 f10;
} NetKindHandler;

extern NetKindHandler net_slot_kind_handlers_short;
extern s32 (*net_schema_id_ops[])();

/* Publish the four values into the shared record, let the installed hook derive
   the 0xC field and hand the record back through OUT. */
s32 net_slot_register_kind_handler(s32 **out, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5)
{
    NetKindHandler *r;
    s32 res = -21;

    if (a1 == 0 && a4 != 0 && a2 != 0 && out != 0) {
        r = &net_slot_kind_handlers_short;
        r->handler = a4;
        r->f4 = a5;
        r->f10 = a3;
        r->schema = a2;
        res = net_schema_id_ops[0](a2);
        *out = (s32 *)r;
        r->required_mask = res;
        res = 0;
    }
    return res;
}
