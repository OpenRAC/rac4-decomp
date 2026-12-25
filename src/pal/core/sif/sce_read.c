/* cflags: @ee29 -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_00123840. */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

extern void func_00129CE0(void *, s32);
extern void func_00126BE0(s32);
extern s32 fs_initialized[];
extern s32 func_00126BC0(s32);
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } F;
extern F *fs_get_iob(s32);
extern void func_0012B010(void);
extern s32 func_00126BB0(s32);
extern s32 sif_call_rpc_retry();
extern F fs_iob_table[];
extern u8 fs_rpc_client[];

typedef struct {
    s32 x0;
    void *x4;
    s32 x8;
    s32 xC;
    void *x10;
    s32 x14;
    s32 x18;
    s32 x1C;
} P;

typedef struct {
    s32 count;
    s32 max;
    s32 init;
    s32 wait;
    u32 attr;
    void *option;
} Q;

extern s32 func_00126BA0(Q *);
extern s32 fs_call_sema_wait(s32);
extern P fs_rpc_send_buffer;
extern s32 D_00164720[];
extern s32 D_001647B4[];
extern s32 fs_rpc_receive_buffer[];
extern char D_00193188[];

/* Reads size bytes from an IOP file into buf, writing back the buffer's cache first. With the
   no-wait flag (0x8000) it returns 0 at once, otherwise it waits and returns the result;
   negative on error. */
s32 sceRead(s32 fd, void *buf, s32 size) {
    F *iob;
    Q sema_param;
    s32 reply;
    s32 sema;
    s32 ok;
    s32 flags;
    s32 no_wait;
    s32 i;
    s32 t;
    s32 *slot;
    P *request = &fs_rpc_send_buffer;

    iob = fs_get_iob(fd);
    fs_call_sema_wait(2);
    if (fs_initialized[0] == 0 || iob == 0 || (flags = iob->x4) == 0) {
        func_0012B010();
        return -9;
    }
    request->xC = iob->x0;
    request->x1C = iob - fs_iob_table;
    sema_param.max = 1;
    sema_param.option = D_00193188;
    request->x10 = buf;
    request->x14 = size;
    sema_param.init = 0;
    sema = func_00126BA0(&sema_param);
    request->x4 = &reply;
    request->x8 = 4;
    request->x0 = sema;
    if (flags & 0x8000) {
        func_00126BE0(D_001647B4[0]);

        slot = D_00164720;

        do {

            i = 0;
            do {
                no_wait = flags & 0x8000;
            } while (0);
        } while (0);
        for (; i < 0x20; i++) {
            if (D_00164720[i] == -1) {
                slot = &D_00164720[i];
                t = request->x0;
                *slot = t;
                request->x0 = -t;
                break;
            }
        }
        func_00126BC0(D_001647B4[0]);
    } else {

        slot = fs_rpc_receive_buffer;
        no_wait = 0;
    }
    if (!(flags & 0x20000000)) {
        func_00129CE0(buf, size);
    }
    func_00129CE0(request, 0x20);
    if (sif_call_rpc_retry(fs_rpc_client, 2, 0, &fs_rpc_send_buffer, 0x20, fs_rpc_receive_buffer, 4, 0, 0, no_wait) < 0) {
        func_00126BB0(sema);
        func_0012B010();
        return -11;
    }
    ok = *(s32 *)((u32)fs_rpc_receive_buffer | 0x20000000);
    func_0012B010();
    if (ok == 0) {
        func_00126BB0(sema);
        return -11;
    }
    if (no_wait) {
        func_00126BB0(sema);
        return 0;
    }
    func_00126BE0(sema);
    func_00126BB0(sema);
    return reply;
}
