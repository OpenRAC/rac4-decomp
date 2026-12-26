/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern s32 net_object_get(s32, s32, s32, s32);
extern s32 net_object_send_changed_fields(s32, s32, s32);

/* Looks up shared object `object_id` and sends its pending field changes; returns the send result. */
s32 net_object_send_changes(s32 object_id, s32 arg1, s32 arg2, s32 arg3)
{
    return net_object_send_changed_fields(net_object_get(object_id, arg1, arg2, arg3), 0, 0);
}
