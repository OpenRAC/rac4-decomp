/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct Obj Obj;
typedef struct { Obj *obj; s32 f4; s32 f8; s32 fC; s32 f10; } Msg;
struct Obj {
    char _p0[0x430];
    void (*f430)(Msg *);
    s32 f434;
    char _p438[0x1C];
    s32 f454;
    char _p458[0x10];
    s32 f468;
};
extern void *libc_memset(void *, s32, s32);
/* Reports a lost peer link to the disconnect callback: state 4, reason 1, code 0xE for a timeout
   (0xD4E9) and 0x25 for anything else. Only for peer connections with a callback. */
void dme_on_peer_close(s32 status, Obj *connection) {
    Msg event;
    if (connection == 0) {
        return;
    }
    if (connection->f468 != 2) {
        return;
    }
    if (connection->f430 == 0) {
        return;
    }
    libc_memset(&event, 0, 0x14);
    event.obj = connection;
    connection->f454 = 4;
    event.f4 = 4;
    event.f8 = 1;
    if (status == 0xD4E9) {
        event.fC = 0xE;
    } else {
        event.fC = 0x25;
    }
    event.f10 = connection->f434;
    connection->f430(&event);
}
