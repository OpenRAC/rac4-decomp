/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

/* Everything the transport needs to open a session. */
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    void (*f28)(void);
    void (*f2C)();
    void (*f30)();
    void (*f34)();
    void (*f38)();
    void (*f3C)();
    void (*f40)();
    void (*f44)();
    void (*f48)();
    void (*f4C)();
    void *f50;
} Setup;

typedef struct {
    u8 pad0[0x474];
    s32 f474;
} Connection;

typedef struct {
    s32 (*open)(Setup *, s32 *);
    void (*close)(s32);
} Transport;

typedef struct {
    u8 pad0[0x3C];
    s32 f3C;
} Config;

typedef struct {
    u8 pad0[0x90];
    s32 f90;
} Driver;

extern Config *dme_runtime;
extern Transport *net_transport_api;
extern Driver *D_00167F40;
extern void *libc_memset(void *, s32, u32);
extern void dme_on_peer_close();
extern void func_01EA5160();
extern void func_01EA51A0();
extern void func_01EA5370();
extern void func_01EA54F0();
extern void dme_on_peer_update();
extern void func_01EA6470();
extern void func_01EA67C0();
extern void func_01EA6A58();

/* Opens the transport's session of a connection that has none yet, with the caller's settings and the callbacks for
 * its events. When that fails, the handle is closed and cleared again and the result is 0x25; otherwise it is 0. */
s32 func_01EA1E48(Connection *connection, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7,
                  s32 mode, void (*done)(void))
{
    Setup setup;
    s32 exclusive;

    if (connection->f474 == 0) {
        switch (mode) {
        case 0:
            exclusive = 1;
            break;
        case 1:
            exclusive = 0;
            break;
        default:
            exclusive = 1;
            break;
        }
        libc_memset(&setup, 0, sizeof(setup));
        if (dme_runtime->f3C == 2) {
            setup.f10 = D_00167F40->f90;
            setup.f1C = 1;
        }
        setup.f0 = a1;
        setup.f4 = a3;
        setup.f14 = a6;
        setup.f18 = a2;
        setup.f8 = a4;
        setup.fC = a5;
        setup.f20 = a7;
        setup.f24 = exclusive;
        setup.f28 = done;
        setup.f2C = dme_on_peer_close;
        setup.f30 = func_01EA51A0;
        setup.f34 = func_01EA5370;
        setup.f38 = func_01EA54F0;
        setup.f3C = dme_on_peer_update;
        setup.f4C = func_01EA5160;
        setup.f40 = func_01EA6470;
        setup.f44 = func_01EA67C0;
        setup.f48 = func_01EA6A58;
        setup.f50 = connection;
        if (net_transport_api->open(&setup, &connection->f474) != 0) {
            net_transport_api->close(connection->f474);
            connection->f474 = 0;
            return 0x25;
        }
    }
    return 0;
}
