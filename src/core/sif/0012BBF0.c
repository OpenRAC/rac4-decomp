/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 fs_initialized[];
extern u8 D_1A9240[];
extern s32 fs_call_sema_wait();
extern void func_0012B010(void);
extern s32 func_00126BB0(s32);
extern s32 func_00126BC0(s32);
extern s32 sif_call_rpc_retry(void *, s32, s32, void *, s32, void *, s32, void *, void *, s32);
extern s32 func_00126BE0(s32);
extern void *fs_get_iob(s32);
extern s32 D_00164734[];
extern s32 D_001646A0[];
extern s32 D_1A8780[];
extern s32 func_00126BA0();
extern void func_00129CE0();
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
} DeviceRequest_12B610;
typedef struct { s32 count; s32 maximum; s32 initial; s32 waiters; u32 attributes; void *option; } SemaphoreParams_12B610;
extern DeviceRequest_12B610 D_1A7B40;
typedef struct { s32 handle; s32 flags; s32 reserved08; s32 reserved0C; } FileEntry_0012BBF0;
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
} WriteRequest_0012BBF0;
extern FileEntry_0012BBF0 D_1A9040[];
extern char D_00193120[];

/* func_0012BBF0: Write size bytes from buffer to descriptor. Send the unaligned prefix inline and
 * the rest by DMA. Return bytes written, zero if queued asynchronously or a negative error. */
s32 func_0012BBF0(s32 descriptor, void *buffer, s32 size) {
    FileEntry_0012BBF0 *entry;
    SemaphoreParams_12B610 params;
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
    WriteRequest_0012BBF0 *request = (WriteRequest_0012BBF0 *)&D_1A7B40;

    entry = fs_get_iob(descriptor);
    fs_call_sema_wait(3);
    if (fs_initialized[0] == 0 || entry == 0 || (flags = entry->flags) == 0) {
        func_0012B010();
        return -9;
    }
    request->handle = entry->handle;
    request->descriptor = entry - D_1A9040;
    params.maximum = 1;
    params.option = D_00193120;
    request->bytes = size;
    request->buffer = (s32)buffer;
    params.initial = 0;
    semaphore = func_00126BA0(&params);
    request->resultAddress = &result;
    request->resultSize = 4;
    request->semaphore = semaphore;
    /* Use the negated semaphore ID as an asynchronous completion token. */
    if (flags & 0x8000) {
        func_00126BE0(D_00164734[0]);
        /* FAKEMATCH: as in func_0012B080 (12AE40.c), the dead store of slot and the nested
         * do { } while (0) groups put the lui of D_001646A0 before i = 0 */
        slot = D_001646A0;
        do {
            index = 0;
            do {
                async = flags & 0x8000;
            } while (0);
        } while (0);
        for (; index < 0x20; index++) {
            if (D_001646A0[index] == -1) {
                slot = &D_001646A0[index];
                token = request->semaphore;
                *slot = token;
                request->semaphore = -token;
                break;
            }
        }
        func_00126BC0(D_00164734[0]);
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
        func_00129CE0(buffer, size);
    }
    buffer = (void *)((u32)buffer | 0x20000000);
    request->prefixLength = prefixLength;
    for (byte = 0; byte < prefixLength; byte++) {
        request->prefix[byte] = ((u8 *)buffer)[byte];
    }
    if (sif_call_rpc_retry(D_1A9240, 3, 0, &D_1A7B40, 0x30, D_1A8780, 4, 0, 0, async) < 0) {
        func_00126BB0(semaphore);
        func_0012B010();
        return -11;
    }
    accepted = *(s32 *)((u32)D_1A8780 | 0x20000000);
    func_0012B010();
    if (accepted == 0) {
        func_00126BB0(semaphore);
        return -11;
    }
    if (async) {
        func_00126BB0(semaphore);
        return 0;
    }
    func_00126BE0(semaphore);
    func_00126BB0(semaphore);
    return result;
}
