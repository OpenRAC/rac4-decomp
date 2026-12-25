/* cflags: @ee296 -O2 -G0 -fno-optimize-sibling-calls */
#include "common.h"
#include "names/resident_data.h"

extern void *func_01EC8EA8();
extern void *func_01EC8F68();
extern void func_01ECCE40();
extern u8 *net_object_context;

/* Finds or creates the record of client `client`, sets its main object to the object limit (meaning
   none) and marks its transfer records in use. */
void func_01ECCCD8(s32 conn, s32 client) {
    u8 *peer;
    s32 object_limit;
    peer = func_01EC8EA8(conn, client);
    if (peer == 0) {
        peer = func_01EC8F68(conn, client);
        if (peer == 0) {
            return;
        }
    }
    object_limit = *(s32 *)(net_object_context + 0x100);
    *(s32 *)(peer + 4) = object_limit;
    func_01ECCE40(peer);
}
