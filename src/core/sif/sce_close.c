/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct { s32 handle; s32 flags; s32 x8; s32 xC; } OpenFile;
typedef struct { s32 semaphore; void *result_address; s32 result_size; s32 handle; s32 file_index; } CloseRequest;
typedef struct { s32 count; s32 max; s32 init; s32 wait; u32 attr; void *option; } SemaphoreParams;

extern OpenFile *fs_get_iob(s32);
extern s32 fs_call_sema_wait(s32);
extern void fs_call_sema_signal(void);
extern s32 create_sema(SemaphoreParams *);
extern s32 delete_sema(s32);
extern void wait_sema(s32);
extern s32 sif_call_rpc_retry(void *, s32, s32, void *, s32, void *, s32, s32, s32, s32);
extern s32 fs_initialized[];
extern OpenFile fs_iob_table[];
extern CloseRequest fs_rpc_send_buffer;
extern u8 fs_rpc_client[];
extern s32 fs_rpc_receive_buffer[];
extern char str_sce_stdio_close_sema[];

/* from rac3-decomp's func_001236C0 */
s32 sceClose(s32 fd) {
    OpenFile *iob;
    SemaphoreParams sema_param;
    s32 reply;
    s32 sema;
    s32 ok;
    CloseRequest *request = &fs_rpc_send_buffer;
    iob = fs_get_iob(fd);
    fs_call_sema_wait(1);
    if (fs_initialized[0] == 0 || iob == 0 || iob->flags == 0) {
        fs_call_sema_signal();
        return -9;
    }
    request->handle = iob->handle;
    request->file_index = iob - fs_iob_table;
    sema_param.max = 1;
    sema_param.init = 0;
    sema_param.option = str_sce_stdio_close_sema;
    sema = create_sema(&sema_param);
    request->semaphore = sema;
    request->result_address = &reply;
    request->result_size = 4;
    if (sif_call_rpc_retry(fs_rpc_client, 1, 0, request, 0x14, fs_rpc_receive_buffer, 4, 0, 0, 0) < 0) {
        delete_sema(sema);
        fs_call_sema_signal();
        return -11;
    }
    iob->flags = 0;
    ok = *(s32 *)((u32)fs_rpc_receive_buffer | 0x20000000);
    fs_call_sema_signal();
    if (ok == 0) {
        delete_sema(sema);
        return -11;
    }
    wait_sema(sema);
    delete_sema(sema);
    if (reply < 0) {
        return reply;
    }
    return 0;
}
