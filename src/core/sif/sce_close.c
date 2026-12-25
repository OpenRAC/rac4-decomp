/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } F_12B5C8;
typedef struct { s32 x0; void *x4; s32 x8; s32 xC; s32 x10; } P_12B5C8;
typedef struct { s32 count; s32 max; s32 init; s32 wait; u32 attr; void *option; } Q_12B5C8;

extern F_12B5C8 *fs_get_iob(s32);
extern s32 fs_call_sema_wait(s32);
extern void func_0012B010(void);
extern s32 func_00126BA0(Q_12B5C8 *);
extern s32 func_00126BB0(s32);
extern void func_00126BE0(s32);
extern s32 sif_call_rpc_retry(void *, s32, s32, void *, s32, void *, s32, s32, s32, s32);
extern s32 fs_initialized[];
extern F_12B5C8 fs_iob_table[];
extern P_12B5C8 fs_rpc_send_buffer;
extern u8 fs_rpc_client[];
extern s32 fs_rpc_receive_buffer[];
extern char D_001930D8[];

/* from rac3-decomp's func_001236C0 */
s32 sceClose(s32 fd) {
    F_12B5C8 *iob;
    Q_12B5C8 sema_param;
    s32 reply;
    s32 sema;
    s32 ok;
    P_12B5C8 *request = &fs_rpc_send_buffer;
    iob = fs_get_iob(fd);
    fs_call_sema_wait(1);
    if (fs_initialized[0] == 0 || iob == 0 || iob->x4 == 0) {
        func_0012B010();
        return -9;
    }
    request->xC = iob->x0;
    request->x10 = iob - fs_iob_table;
    sema_param.max = 1;
    sema_param.init = 0;
    sema_param.option = D_001930D8;
    sema = func_00126BA0(&sema_param);
    request->x0 = sema;
    request->x4 = &reply;
    request->x8 = 4;
    if (sif_call_rpc_retry(fs_rpc_client, 1, 0, request, 0x14, fs_rpc_receive_buffer, 4, 0, 0, 0) < 0) {
        func_00126BB0(sema);
        func_0012B010();
        return -11;
    }
    iob->x4 = 0;
    ok = *(s32 *)((u32)fs_rpc_receive_buffer | 0x20000000);
    func_0012B010();
    if (ok == 0) {
        func_00126BB0(sema);
        return -11;
    }
    func_00126BE0(sema);
    func_00126BB0(sema);
    if (reply < 0) {
        return reply;
    }
    return 0;
}
