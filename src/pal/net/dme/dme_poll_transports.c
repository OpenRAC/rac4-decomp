/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"
/* Resets the net slot table and polls the four net objects, recording a status for each. */

typedef struct Obj {
    char _p0[0x454];
    s32 f454;
    char _p458[0x10];
    s32 f468;
    char _p46C[0x4];
    s32 f470;
    s32 f474;
} Obj;

typedef struct {
    Obj *obj;
    s32 status;
} Slot;

typedef struct {
    s32 size;
    Slot slots[4];
    s32 f24;
} SlotTable;

typedef struct {
    char _p0[0x14];
    s32 f14;
} Session;

typedef struct {
    char _p0[0x64];
    s32 (*f64)(s32);
    s32 (*f68)(s32);
} Iface;

typedef struct {
    char _p0[0x1C];
    s32 (*f1C)(s32, s32);
} Transport;

typedef struct {
    char _p0[0x40];
    s32 (*f40)(s32);
} Filter;

typedef struct {
    s32 (*f0)(Obj *, s32);
    char _p4[0x14];
    s32 (*f18)(Obj *);
} Handler;

extern void libc_memset(void *, s32, s32);
extern Obj *dme_connection_at(u32);
extern s32 dme_map_transport_error(s32);
extern s32 func_01EA7538(void);
extern s32 D_00167FF0;
extern Iface *D_00167FC0;
extern Session *D_00167F7C;
extern Transport *D_00167FAC;
extern Filter *D_00167FBC;
extern Handler *D_00167FB0;
extern s32 D_001B1EA8[4];
extern SlotTable dme_poll_report;

/* Polls all transports and each of the four connections with the given mode, records a status
   per connection in the poll report and returns the last error (0 when all are fine). */
s32 dme_poll_transports(s32 mode) {
    s32 size = sizeof(SlotTable);
    s32 error = 0;
    s32 status;
    u8 i;
    Obj *connection;

    libc_memset(D_001B1EA8, 0, sizeof(D_001B1EA8));
    libc_memset(&dme_poll_report, 0, size);
    dme_poll_report.size = size;
    if (D_00167FF0 != 0) {
        if (mode != 0) {
            status = D_00167FC0->f68(D_00167F7C->f14) != 0 ? 0x25 : 0;
        } else {
            status = D_00167FC0->f64(D_00167F7C->f14) != 0 ? 0x25 : 0;
        }
        if (status != 0) {
            dme_poll_report.f24 = status;
            return status;
        }
        if (dme_poll_report.f24 != 0) {
            error = dme_poll_report.f24;
        }
    }
    for (i = 0; i < 4; i++) {
        connection = dme_connection_at(i);
        dme_poll_report.slots[i].obj = connection;
        dme_poll_report.slots[i].status = 0;
        if (connection == 0) {
            continue;
        }
        if (connection->f454 == 1 || connection->f454 == 2) {
            if (connection->f468 != 2) {
                status = dme_map_transport_error(D_00167FAC->f1C(connection->f470, mode));
                if (status != 0) {
                    dme_poll_report.slots[i].status = status;
                    error = status;
                    continue;
                }
            }
            if (connection->f474 != 0 && mode != 0) {
                status = D_00167FBC->f40(connection->f474) != 0 ? 0x25 : 0;
                if (status != 0) {
                    dme_poll_report.slots[i].status = status;
                    error = status;
                    continue;
                }
            }
            if (D_001B1EA8[i] != 0) {
                dme_poll_report.slots[i].status = 0xC;
                error = 0xC;
                continue;
            }
        }
        if (D_00167FB0 != 0 && D_00167FB0->f18(connection) != 0) {
            status = D_00167FB0->f0(connection, mode);
            if (status != 0) {
                dme_poll_report.slots[i].status = status;
                error = status;
            }
        }
    }
    func_01EA7538();
    return error;
}
