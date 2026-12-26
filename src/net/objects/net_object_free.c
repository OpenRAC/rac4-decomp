/* cflags: @ee296 -O2 -G0 */
#include "net_transfer_record.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    char _p0[4];
    s32 slot_state;
    s32 f8;
    s32 fC;
    s32 owner;
} Node;

extern void dme_free_slot(s32 *arg0);
extern s32 *net_client_record_get(s32, s32);
extern s32 net_object_unlink(s32 id);
extern Node *net_object_get(s32 arg0);
extern void net_object_call_destroy_handler(u32 a0, s32 a1);

/* Frees an object: runs its type's handler, unlinks it, releases its buffers and clears its
   table slot. Returns 8 when there is no connection or object. */
s32 net_object_free(s32 id) {
    Node *object[1];
    s32 connection;
    s32 *client_record;
    s32 r = 8;

    connection = (s32)net_context.session;
    if (connection == 0) {
        return r;
    }
    object[0] = net_object_get(id);
    if (object[0] == NULL) {
        return r;
    }
    net_object_call_destroy_handler(object[0]->owner, id);
    object[0] = net_object_get(id);
    if (object[0] != NULL) {
        net_object_unlink(id);
        object[0]->slot_state = 1;
        client_record = net_client_record_get(connection, object[0]->owner);
        if (client_record != NULL && (id < client_record[2] || id >= client_record[2] + client_record[3])) {
            object[0]->slot_state = 0;
        }
        dme_free_slot((s32 *)((u8 *)object[0] + 0x28));
        dme_free_slot((s32 *)((u8 *)object[0] + 0x24));
        dme_free_slot((s32 *)((u8 *)object[0] + 0x40));
        dme_free_slot((s32 *)((u8 *)object[0] + 0x44));
        dme_free_slot((s32 *)object);
        net_context.objects[id] = 0;
    }
    return 0;
}

/* Release every occupied transfer record. */
s32 net_object_free_all(void) {
    u32 i;
    for (i = 0; i < ((NetTransferRecordTable *)net_object_context)->object_capacity; i++) {
        if (net_context.objects[i] != 0) {
            net_object_free(i);
        }
    }
    return 0;
}
