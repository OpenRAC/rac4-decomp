/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct Obj Obj;
typedef struct Sub Sub;
typedef struct { char _p0[0x2C]; void (*send)(Sub *, s32, s32, void *); void (*receive)(Sub *, u8 *, s32, s32 *, s32 *); } SubVT;
struct Sub { char _p0[8]; SubVT *methods; };
typedef struct { char _p0[0x60]; void (*process_input)(Obj *, u8 *, s32, s32 *, s32 *); } HttpsConnectionMethods;
struct Obj { HttpsConnectionMethods *vt; char _p4[0x1C]; Sub *socket; char _p24[0x8AA0]; s32 secure_session; s32 secure_state; };
typedef struct { s32 outData; s32 inLen; s32 outLen; s32 status; } Io;
extern void *libc_memset(void *, s32, u32);
extern void http_connection_set_state(Obj *, s32);

// Reads a block from the sub-object into a local buffer, lets the object transform it (virtual slot 0x60) and hands the result back to the sub-object; signals state 10 when the object is in state 0x20.
void https_connection_finish_handshake(Obj *o) {
    s32 out[4];
    u8 buf[0x8000];
    Io io;

    libc_memset(buf, 0, sizeof(buf));
    io.inLen = 0;
    io.status = 0;
    if (o->secure_state != 0x20) {
        o->socket->methods->receive(o->socket, buf, sizeof(buf), &io.inLen, &io.status);
        o->vt->process_input(o, buf, io.inLen, &io.outData, &io.outLen);
        if (io.outLen > 0) {
            o->socket->methods->send(o->socket, io.outData, io.outLen, out);
        }
        libc_memset(buf, 0, sizeof(buf));
        io.inLen = 0;
    } else {
        http_connection_set_state(o, 10);
    }
}
