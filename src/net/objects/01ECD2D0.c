/* cflags: @ee296 -O2 -G0 -falign-loops=1 */
#include "net_transfer_record.h"
#include "names/resident_data.h"

extern void *func_01EC8EA8(void *arg0, s32 arg1);
extern void func_01EC90E0(void *arg0, s32 arg1);
extern void *func_01EC98E8(u32 arg0);

/* Records object `arg0` as the local client's main object and sends the local record to
   everyone. Returns 0, or an error when there is no session or the object is missing or not
   owned here. */
s32 func_01ECD2D0(s32 object_id) {
    NetGroupIndexContext *conn;
    void *peer;
    void *object;

    conn = net_context.f138;
    if (conn == 0) {
        return 8;
    }
    peer = func_01EC8EA8(conn, conn->f404);
    if (peer == 0) {
        return 0x15;
    }
    object = func_01EC98E8(object_id);
    if (object == 0) {
        return 0x1E;
    }
    if (*(s32 *)((u32)object + 0xC) != conn->f404) {
        return 8;
    }
    *(s32 *)((u32)peer + 0x4) = object_id;
    func_01EC90E0(conn, -1);
    return 0;
}
