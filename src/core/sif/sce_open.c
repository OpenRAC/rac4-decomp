/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"
/* Ported from rac3-decomp's func_00123430 (src/boot_elf/core/123430.c, GPL-3.0), the same code in both games. */

extern int func_00126BB0();
extern s32 func_00126BB0(s32);
extern s32 func_00126BC0(s32);
extern s32 fs_iob_sema;
extern u8 fs_iob_table[];
extern s32 fs_initialized[];
typedef struct {
    s32 sema;
    void *res;
    s32 x8;
    s32 flags;
    s32 mode;
    char name[0x400];
    s32 fd;
} OpenArg_123430;
typedef struct {
    s32 res;
    s32 flags;
} Fd_123430;
typedef struct {
    s32 attr;
    s32 option;
    s32 init_count;
    s32 max_count;
    s32 numWaitThreads;
    void *name;
} Sema_123430;
extern OpenArg_123430 fs_rpc_send_buffer;
extern u8 fs_iob_table[];
extern u8 fs_rpc_client[];
extern u8 fs_rpc_receive_buffer[];
extern char D_001930C0[];
extern s32 fs_iob_sema;
extern s32 fs_call_sema_wait(void);
extern void sceFsInit(void);
extern s32 func_0012B270(void);
extern void func_0012B010(void);
extern Fd_123430 *fs_new_iob(void);
extern s32 func_00126BA0(Sema_123430 *);
extern s32 func_00126BE0(s32);
extern s32 sif_call_rpc_retry(void *, s32, s32, void *, s32, void *, s32, void *, void *, s32);
/* Opens a file on the IOP by name with the given flags, waiting for the reply. Returns a
   descriptor, or a negative error. */
s32 sceOpen(const char *name, s32 flags, ...) {
    char *ap;
    OpenArg_123430 *request;
    Fd_123430 *iob;
    s32 iob_index;
    s32 i;
    s32 sema;
    s32 ok;
    s32 mode;
    Sema_123430 sema_param;
    s32 reply[4];
    request = &fs_rpc_send_buffer;
    ((s32 (*)(s32))fs_call_sema_wait)(0);
    if (fs_initialized[0] == 0) {
        sceFsInit();
    }
    if (func_0012B270() != 0) {
        func_0012B010();
        return 0xFFFEFFFC;
    }
    iob = fs_new_iob();
    if (iob == 0) {
        func_0012B010();
        return -0x13;
    }
    ap = (char *)__builtin_next_arg(flags)
         - (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8);
    mode = *(s32 *)ap;
    i = 0;
    if ((request->name[0] = name[0]) != 0) {
        while (++i < 0x400) {
            if ((request->name[i] = name[i]) == 0) break;
        }
    }
    if (i == 0x400) {
        request->name[0x3FF] = 0;
    }
    iob_index = ((u8 *)iob - fs_iob_table) >> 4;
    request->flags = flags & 0x7FFFFFFF;
    request->mode = mode;
    sema_param.option = 1;
    sema_param.name = D_001930C0;
    request->fd = iob_index;
    sema_param.init_count = 0;
    sema = func_00126BA0(&sema_param);
    request->res = reply;
    request->sema = sema;
    request->x8 = 4;
    if (sif_call_rpc_retry(fs_rpc_client, 0, 0, &fs_rpc_send_buffer, 0x418, fs_rpc_receive_buffer, 4, 0, 0, 0) < 0) {
        func_00126BB0(sema);
        func_0012B010();
        return -0xB;
    }
    ok = *(s32 *)((u32)fs_rpc_receive_buffer | 0x20000000);
    func_0012B010();
    if (ok == 0) {
        func_00126BB0(sema);
        return -0xB;
    }
    func_00126BE0(sema);
    func_00126BB0(sema);
    if (reply[0] < 0) {
        func_00126BE0(fs_iob_sema);
        iob->flags = 0;
        func_00126BC0(fs_iob_sema);
        return reply[0];
    }
    ok = iob_index;
    func_00126BE0(fs_iob_sema);
    iob->res = reply[0];
    iob->flags |= flags;
    func_00126BC0(fs_iob_sema);
    return ok;
}
extern s32 sif_call_rpc_retry();
extern u8 fs_rpc_client[];
