/* cflags: @ee296 -O2 -G0 */
#include "net_transfer_record.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    char _p0[4];
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
} Node;

extern void dme_free_slot(s32 *arg0);
extern s32 *func_01EC8EA8(s32, s32);
extern s32 func_01EC9858(s32 id);
extern Node *func_01EC98E8(s32 arg0);
extern void func_01EC9C40(u32 a0, s32 a1);

/* Frees an object: runs its type's handler, unlinks it, releases its buffers and clears its
   table slot. Returns 8 when there is no connection or object. */
s32 func_01EC9CB0(s32 id) {
    Node *object[1];
    s32 connection;
    s32 *client_record;
    s32 r = 8;

    connection = (s32)net_context.f138;
    if (connection == 0) {
        return r;
    }
    object[0] = func_01EC98E8(id);
    if (object[0] == NULL) {
        return r;
    }
    func_01EC9C40(object[0]->f10, id);
    object[0] = func_01EC98E8(id);
    if (object[0] != NULL) {
        func_01EC9858(id);
        object[0]->f4 = 1;
        client_record = func_01EC8EA8(connection, object[0]->f10);
        if (client_record != NULL && (id < client_record[2] || id >= client_record[2] + client_record[3])) {
            object[0]->f4 = 0;
        }
        dme_free_slot((s32 *)((u8 *)object[0] + 0x28));
        dme_free_slot((s32 *)((u8 *)object[0] + 0x24));
        dme_free_slot((s32 *)((u8 *)object[0] + 0x40));
        dme_free_slot((s32 *)((u8 *)object[0] + 0x44));
        dme_free_slot((s32 *)object);
        net_context.f17C[id] = 0;
    }
    return 0;
}

/* Release every occupied transfer record. */
s32 func_01ECA098(void) {
    u32 i;
    for (i = 0; i < ((NetTransferRecordTable *)net_object_context)->f100; i++) {
        if (net_context.f17C[i] != 0) {
            func_01EC9CB0(i);
        }
    }
    return 0;
}
