/* cflags: @ee296 -O2 -G0 */
#include "net_transfer_record.h"
#include "names/resident_data.h"

typedef struct { char _p0[0xC]; s32 fC; s32 f10; } Node;
extern Node *func_01EC98E8(s32);
extern s32 func_01EC9DD0(s32);
extern s32 func_01EC9858(s32);
extern void func_01EC9CB0(s32);
/* Deletes an object: broadcasts the removal when the local client owns it, otherwise only
   unlinks and frees it here. */
s32 func_01EC9E90(s32 id) {
    NetGroupIndexContext *connection = net_context.f138;
    Node *object;
    if (connection == 0) {
        return 8;
    }
    object = func_01EC98E8(id);
    if (object == 0) {
        return 8;
    }
    if (object->f10 == connection->f404) {
        func_01EC9DD0(id);
        return 0;
    }
    if (object->fC == connection->f404) {
        func_01EC9858(id);
    }
    func_01EC9CB0(id);
    return 0;
}
