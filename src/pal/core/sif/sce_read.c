/* cflags: @ee29 -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_00123840. */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

extern void sif_write_back_dcache(void *, s32);
extern void wait_sema(s32);
extern s32 fs_initialized[];
extern s32 signal_sema(s32);
typedef struct { s32 handle; s32 flags; s32 x8; s32 xC; } OpenFile;
extern OpenFile *fs_get_iob(s32);
extern void fs_call_sema_signal(void);
extern s32 delete_sema(s32);
extern s32 sif_call_rpc_retry();
extern OpenFile fs_iob_table[];
extern u8 fs_rpc_client[];

typedef struct {
    s32 semaphore;
    void *result_address;
    s32 result_size;
    s32 handle;
    void *buffer;
    s32 size;
    s32 x18;
    s32 file_index;
} ReadRequest;

typedef struct {
    s32 count;
    s32 max;
    s32 init;
    s32 wait;
    u32 attr;
    void *option;
} SemaphoreParams;

extern s32 create_sema(SemaphoreParams *);
extern s32 fs_call_sema_wait(s32);
extern ReadRequest fs_rpc_send_buffer;
extern s32 fs_pending_reply_slots[];
extern s32 fs_reply_slot_semaphore[];
extern s32 fs_rpc_receive_buffer[];
extern char str_sce_stdio_read_sema[];

/* Reads size bytes from an IOP file into buf, writing back the buffer's cache first. With the
   no-wait flag (0x8000) it returns 0 at once, otherwise it waits and returns the result;
   negative on error. */
s32 sceRead(s32 fd, void *buf, s32 size) {
    OpenFile *iob;
    SemaphoreParams sema_param;
    s32 reply;
    s32 sema;
    s32 ok;
    s32 flags;
    s32 no_wait;
    s32 i;
    s32 t;
    s32 *slot;
    ReadRequest *request = &fs_rpc_send_buffer;

    iob = fs_get_iob(fd);
    fs_call_sema_wait(2);
    if (fs_initialized[0] == 0 || iob == 0 || (flags = iob->flags) == 0) {
        fs_call_sema_signal();
        return -9;
    }
    request->handle = iob->handle;
    request->file_index = iob - fs_iob_table;
    sema_param.max = 1;
    sema_param.option = str_sce_stdio_read_sema;
    request->buffer = buf;
    request->size = size;
    sema_param.init = 0;
    sema = create_sema(&sema_param);
    request->result_address = &reply;
    request->result_size = 4;
    request->semaphore = sema;
    if (flags & 0x8000) {
        wait_sema(fs_reply_slot_semaphore[0]);

        slot = fs_pending_reply_slots;

        do {

            i = 0;
            do {
                no_wait = flags & 0x8000;
            } while (0);
        } while (0);
        for (; i < 0x20; i++) {
            if (fs_pending_reply_slots[i] == -1) {
                slot = &fs_pending_reply_slots[i];
                t = request->semaphore;
                *slot = t;
                request->semaphore = -t;
                break;
            }
        }
        signal_sema(fs_reply_slot_semaphore[0]);
    } else {

        slot = fs_rpc_receive_buffer;
        no_wait = 0;
    }
    if (!(flags & 0x20000000)) {
        sif_write_back_dcache(buf, size);
    }
    sif_write_back_dcache(request, 0x20);
    if (sif_call_rpc_retry(fs_rpc_client, 2, 0, &fs_rpc_send_buffer, 0x20, fs_rpc_receive_buffer, 4, 0, 0, no_wait) < 0) {
        delete_sema(sema);
        fs_call_sema_signal();
        return -11;
    }
    ok = *(s32 *)((u32)fs_rpc_receive_buffer | 0x20000000);
    fs_call_sema_signal();
    if (ok == 0) {
        delete_sema(sema);
        return -11;
    }
    if (no_wait) {
        delete_sema(sema);
        return 0;
    }
    wait_sema(sema);
    delete_sema(sema);
    return reply;
}
