/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 fs_initialized[];
extern u8 fs_rpc_client_short[];
extern s32 fs_call_sema_wait();
extern void fs_call_sema_signal(void);
extern s32 delete_sema(s32);
extern s32 signal_sema(s32);
extern s32 sif_call_rpc_retry(void *, s32, s32, void *, s32, void *, s32, void *, void *, s32);
extern s32 wait_sema(s32);
extern void *fs_get_iob(s32);
extern s32 fs_reply_slot_semaphore[];
extern s32 fs_pending_reply_slots[];
extern s32 fs_rpc_receive_buffer_short[];
extern s32 create_sema();
extern void sif_write_back_dcache();
typedef struct {
    s32 semaphore;
    void *resultAddress;
    s32 resultSize;
    char name[0x400];
    u8 input[0x400];
    s32 command;
    u32 inputSize;
    void *output;
    u32 outputSize;
} DevctlRequest;
typedef struct { s32 count; s32 maximum; s32 initial; s32 waiters; u32 attributes; void *option; } SemaphoreParams;
extern DevctlRequest fs_rpc_send_buffer_short;
typedef struct { s32 handle; s32 flags; s32 reserved08; s32 reserved0C; } OpenFileEntry;
typedef struct {
    s32 semaphore;
    void *resultAddress;
    s32 resultSize;
    s32 handle;
    s32 buffer;
    s32 bytes;
    s32 prefixLength;
    u8 prefix[16];
    s32 descriptor;
} WriteRequest;
extern OpenFileEntry fs_iob_table_short[];
extern char str_sce_stdio_write_sema[];

/* `fs_write`: Write size bytes from buffer to descriptor. Send the unaligned prefix inline and
 * the rest by DMA. Return bytes written, zero if queued asynchronously or a negative error. */
s32 fs_write(s32 descriptor, void *buffer, s32 size) {
    OpenFileEntry *entry;
    SemaphoreParams params;
    s32 result;
    s32 semaphore;
    s32 accepted;
    s32 flags;
    s32 async;
    s32 index;
    s32 prefixLength;
    s32 byte;
    u32 start;
    s32 *slot;
    s32 token;
    WriteRequest *request = (WriteRequest *)&fs_rpc_send_buffer_short;

    entry = fs_get_iob(descriptor);
    fs_call_sema_wait(3);
    if (fs_initialized[0] == 0 || entry == 0 || (flags = entry->flags) == 0) {
        fs_call_sema_signal();
        return -9;
    }
    request->handle = entry->handle;
    request->descriptor = entry - fs_iob_table_short;
    params.maximum = 1;
    params.option = str_sce_stdio_write_sema;
    request->bytes = size;
    request->buffer = (s32)buffer;
    params.initial = 0;
    semaphore = create_sema(&params);
    request->resultAddress = &result;
    request->resultSize = 4;
    request->semaphore = semaphore;
    /* Use the negated semaphore ID as an asynchronous completion token. */
    if (flags & 0x8000) {
        wait_sema(fs_reply_slot_semaphore[0]);
        /* FAKEMATCH: as in func_0012B080 (12AE40.c), the dead store of slot and the nested
         * do { } while (0) groups put the lui of `fs_pending_reply_slots` before i = 0 */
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
        /* FAKEMATCH: dead store; it makes buf & 0xF available here, so gcse PRE computes it
         * before async = 0 */
        prefixLength = (u32)buffer & 0xF;
        async = 0;
    }
    if (((u32)buffer & 0xF) == 0) {
        prefixLength = 0;
    } else {
        start = (u32)buffer - 16;
        prefixLength = (((u32)buffer >> 4) << 4) - start;
    }
    if (size < prefixLength) {
        prefixLength = size;
    }
    if (!(flags & 0x20000000)) {
        sif_write_back_dcache(buffer, size);
    }
    buffer = (void *)((u32)buffer | 0x20000000);
    request->prefixLength = prefixLength;
    for (byte = 0; byte < prefixLength; byte++) {
        request->prefix[byte] = ((u8 *)buffer)[byte];
    }
    if (sif_call_rpc_retry(fs_rpc_client_short, 3, 0, &fs_rpc_send_buffer_short, 0x30, fs_rpc_receive_buffer_short, 4, 0, 0, async) < 0) {
        delete_sema(semaphore);
        fs_call_sema_signal();
        return -11;
    }
    accepted = *(s32 *)((u32)fs_rpc_receive_buffer_short | 0x20000000);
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
