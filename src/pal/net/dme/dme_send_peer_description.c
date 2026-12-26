/* cflags: @ee296 -O2 -G0 */
#include "pal/net_registry.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct Obj Obj;
typedef struct Msg Msg;

struct Obj {
    char pad0[0x400];
    u8 *f400;
    s32 f404;
    char pad1[0x58];
    s32 f460;
    s32 f464;
};

struct Msg {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    s16 f4;
    s32 f8;
    s32 fC;
    Obj *f10;
    u8 f14;
    char pad15[3];
    s32 f18;
    s32 f1C;
    char pad20[0x24];
    s32 f44;
    s32 f48;
    void *f4C;
};

extern void *libc_memset(void *, s32, s32);
extern s32 dme_get_connected_recipients(Obj *, void *);
extern s32 dme_route_message(void *, void *, s32);
extern s32 dme_client_byte(s32);

void dme_send_peer_description(Obj *arg0, s32 arg1) {
    Msg msg;
    char res[0x30];
    u8 *p;
    s32 r = 0;

    if (arg0->f404 != 0x100 && (p = arg0->f400) != 0) {
        msg.f1 = dme_client_byte(arg0->f404);
        msg.f0 = p[0xC];
        msg.f2 = p[0x10];
        msg.f3 = p[0x14];
        msg.f8 = *(s32 *)(p + 0x1C);
        msg.fC = arg0->f464;
        if (net_object_context != 0) {
            r = net_object_context->f18(&msg.f4);
        } else {
            msg.f4 = 0;
        }
        if (r == 0) {
            libc_memset(&msg.f10, 0, 0x40);
            msg.f10 = arg0;
            msg.f14 = 0x50;
            msg.f44 = arg0->f460;
            msg.f18 = 0x16;
            msg.f1C = arg1;
            msg.f48 = 0x10;
            msg.f4C = &msg;
            if (arg1 == -1) {
                dme_get_connected_recipients(arg0, &msg.f1C);
            }
            dme_route_message(&msg.f10, res, 0);
        }
    }
}
