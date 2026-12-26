/* cflags: @ee296 -O2 -G0 */
#include "net_transfer_record.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { char _p0[0xC]; s32 fC; s32 owner_index; } SharedObject;
extern SharedObject *net_object_get(s32);
extern s32 net_object_destroy(s32);
extern s32 net_object_unlink(s32);
extern void net_object_free(s32);
/* Deletes an object: broadcasts the removal when the local client owns it, otherwise only
   unlinks and frees it here. */
s32 net_object_delete(s32 id) {
    NetGroupIndexContext *connection = net_context.session;
    SharedObject *object;
    if (connection == 0) {
        return 8;
    }
    object = net_object_get(id);
    if (object == 0) {
        return 8;
    }
    if (object->owner_index == connection->local_client) {
        net_object_destroy(id);
        return 0;
    }
    if (object->fC == connection->local_client) {
        net_object_unlink(id);
    }
    net_object_free(id);
    return 0;
}
