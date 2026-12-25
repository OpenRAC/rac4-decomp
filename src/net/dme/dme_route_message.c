/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { char _p0[0x468]; s32 f468; } Obj_46c;
typedef struct { s32 w[11]; } Sub_2c;
typedef struct { Obj_46c *obj; u8 f4; char _p5[3]; s32 f8; Sub_2c sub; s32 f38; s32 f3C; } Req_40;
typedef struct { s32 f0; Sub_2c sub; } Res_30;
typedef struct { u8 kind; char _p1[3]; Obj_46c *obj; Res_30 *res; } Cb_c;
extern s32 func_01EAAB18(s32, s32, s32, s32, void (*)(), Cb_c *);
extern void func_01EA11F8();
extern s32 dme_map_transport_error(s32);
/* Queues a message of the given group with a callback that sends it, choosing the fragmented
   kind for payloads of 0x1FF bytes or more. Returns the status stored in the result record. */
s32 dme_route_message(Req_40 *request, Res_30 *result, s32 group) {
    Cb_c cb;
    Obj_46c *connection = request->obj;
    s32 r;
    u8 k;
    s32 size;
    if (connection == 0) {
        return 0x17;
    }
    if (connection->f468 == 4) {
        return 0xF;
    }
    result->sub = request->sub;
    size = request->f38;
    if (size >= 0x1FF) {
        cb.kind = request->f4 | 0x50;
    } else {
        cb.kind = request->f4;
    }
    cb.obj = connection;
    cb.res = result;
    r = func_01EAAB18(group, request->f8, request->f3C, size, func_01EA11F8, &cb);
    if (r != 0 && result->f0 == 0) {
        result->f0 = dme_map_transport_error(r);
    }
    return result->f0;
}
