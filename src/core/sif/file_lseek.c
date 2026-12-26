/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 signal_sema(s32);
extern s32 sif_call_rpc_retry(void *, s32, s32, void *, s32, void *, s32, void *, void *, s32);
extern s32 delete_sema(s32);
typedef struct { s32 handle; s32 flags; s32 reserved08; s32 reserved0C; } FileDescriptorEntry;
typedef struct { s32 semaphore; void *resultAddress; s32 resultSize; s32 handle; s32 offsetOrBuffer; s32 originOrSize; s32 seekDescriptor; s32 readDescriptor; } FileTransferRequest;
typedef struct { s32 count; s32 maximum; s32 initial; s32 waiters; u32 attributes; void *option; } SemaphoreParams_12AE40;
extern s32 fs_initialized[];
extern s32 fs_reply_slot_semaphore[];
extern s32 fs_pending_reply_slots[];
extern FileDescriptorEntry fs_iob_table[];
extern FileTransferRequest fs_rpc_send_buffer;
extern u8 fs_rpc_client[];
extern s32 fs_rpc_receive_buffer[];
extern char str_sce_stdio_lseek_sema[];
extern void *fs_get_iob(s32);
extern s32 fs_call_sema_wait();
extern void fs_call_sema_signal(void);
extern s32 create_sema();
extern s32 delete_sema();
extern s32 signal_sema();
extern s32 wait_sema(s32);
extern s32 sif_call_rpc_retry();

/* sce_lseek: Seek descriptor by offset relative to whence. Return the new position, zero for
 * an asynchronous submission or a negative error. */
s32 file_lseek(s32 descriptor, s32 offset, s32 whence) {
    FileDescriptorEntry *entry;
    SemaphoreParams_12AE40 params;
    s32 result;
    s32 semaphore;
    s32 accepted;
    s32 flags;
    s32 async;
    s32 index;
    s32 token;
    s32 *slot;
    FileTransferRequest *request = &fs_rpc_send_buffer;

    entry = fs_get_iob(descriptor);
    fs_call_sema_wait(4);
    if (fs_initialized[0] == 0 || entry == 0 || (flags = entry->flags) == 0) {
        fs_call_sema_signal();
        return -9;
    }
    request->handle = entry->handle;
    request->offsetOrBuffer = offset;
    request->originOrSize = whence;
    /* Seek ends with the descriptor here. The read request places it one word later. */
    request->seekDescriptor = entry - fs_iob_table;
    params.maximum = 1;
    params.option = str_sce_stdio_lseek_sema;
    params.initial = 0;
    semaphore = create_sema(&params);
    request->resultAddress = &result;
    request->resultSize = 4;
    request->semaphore = semaphore;
    if (flags & 0x8000) {
        wait_sema(fs_reply_slot_semaphore[0]);
        /* FAKEMATCH: dead store of slot; gcse PRE reuses its high(D_0019DD10) so the lui leads
         * i = 0, and the nested do { } while (0) groups keep the async copy below the call and
         * give async $s2, s $s3 (global.c priority), as in boot_elf func_00123840 */
        slot = fs_pending_reply_slots;
        do {
            index = 0;
            do {
                async = flags & 0x8000;
            } while (0);
        } while (0);
        for (; index < 0x20; index++) {
            if (fs_pending_reply_slots[index] == -1) {
                slot = &fs_pending_reply_slots[index];
                token = request->semaphore;
                *slot = token;
                request->semaphore = -token;
                break;
            }
        }
        signal_sema(fs_reply_slot_semaphore[0]);
    } else {
        /* FAKEMATCH: dead stores of slot (flow deletes them): their high(D_001C6A00) and
         * high(D_001C5F40) come before async = 0 for gcse PRE, as in boot_elf func_00123840 */
        slot = (s32 *)fs_rpc_client;
        slot = fs_rpc_receive_buffer;
        async = 0;
    }
    if (sif_call_rpc_retry(fs_rpc_client, 4, 0, &fs_rpc_send_buffer, 0x1C, fs_rpc_receive_buffer, 4, 0, 0, async) < 0) {
        delete_sema(semaphore);
        fs_call_sema_signal();
        return -11;
    }
    accepted = *(s32 *)((u32)fs_rpc_receive_buffer | 0x20000000);
    fs_call_sema_signal();
    if (accepted == 0) {
        delete_sema(semaphore);
        return -11;
    }
    if (async) {
        delete_sema(semaphore);
        return 0;
    }
    wait_sema(semaphore);
    delete_sema(semaphore);
    return result;
}
