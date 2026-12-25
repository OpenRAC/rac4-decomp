/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/resident_data.h"

typedef struct Node { char _p0[0x40]; s32 *f40; char _p44[8]; struct Node *f4C; } Node;
typedef struct { s32 f0; s32 f4; u32 f8; s32 fC; } Ev;
typedef struct { char _p0[0x148]; void (*f148)(Ev *); s32 f14C; } Ctx;
typedef struct { char _p0[0x10]; s32 f10; } Clock;
typedef struct { s32 f0; } Grp;
extern Ctx *net_object_context;
extern Clock *dme_runtime;
extern Node *D_001B7384;
extern Grp *func_01EC8EA8(s32, u32);
extern Grp *func_01EC8F68(s32, u32);
extern s32 func_01EA47E8(s32, u32);
extern void func_01ECCE40(Grp *);
extern void func_01EC90E0(s32, u32);
/* Adds client `client`: creates its record if needed, stamps the current time, marks its transfer
   records in use, clears the sent times of every local object for it, reports the event and
   sends it the local record. */
void func_01ECCD48(s32 conn, u32 client) {
    Grp *peer;
    Node *object;
    Ctx *context;
    if (client >= 256) {
        return;
    }
    if (conn == 0) {
        return;
    }
    peer = func_01EC8EA8(conn, client);
    if (peer == 0) {
        peer = func_01EC8F68(conn, client);
    }
    if (func_01EA47E8(conn, client) == 0) {
        return;
    }
    peer->f0 = dme_runtime->f10;
    func_01ECCE40(peer);
    for (object = D_001B7384; object != 0; object = object->f4C) {
        object->f40[client] = 0;
    }
    context = net_object_context;
    if (context->f148 != 0) {
        Ev event;
        event.fC = context->f14C;
        event.f0 = 0;
        event.f4 = conn;
        event.f8 = client;
        context->f148(&event);
    }
    func_01EC90E0(conn, client);
}
