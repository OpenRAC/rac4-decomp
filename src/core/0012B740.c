/* cflags: @ee29 -O2 -G0 */
#include "common.h"

extern s32 func_00126BC0(s32);
extern s32 func_0012AA70(void *, s32, s32, void *, s32, void *, s32, void *, void *, s32);
extern s32 func_00126BB0(s32);
typedef struct { s32 handle; s32 flags; s32 reserved08; s32 reserved0C; } FileDescriptorEntry;
typedef struct { s32 semaphore; void *resultAddress; s32 resultSize; s32 handle; s32 offsetOrBuffer; s32 originOrSize; s32 seekDescriptor; s32 readDescriptor; } FileTransferRequest;
typedef struct { s32 count; s32 maximum; s32 initial; s32 waiters; u32 attributes; void *option; } SemaphoreParams_12AE40;
extern s32 D_00164724[];
extern s32 D_00164734[];
extern s32 D_001646A0[];
extern FileDescriptorEntry D_001A9040[];
extern FileTransferRequest D_001A7B40;
extern u8 D_001A9240[];
extern s32 D_001A8780[];
extern char D_001930F0[];
extern void *func_0012AB60(s32);
extern s32 func_0012AFE0();
extern void func_0012B010(void);
extern s32 func_00126BA0();
extern s32 func_00126BB0();
extern s32 func_00126BC0();
extern s32 func_00126BE0(s32);
extern s32 func_0012AA70();

/* sce_lseek: Seek descriptor by offset relative to whence. Return the new position, zero for
 * an asynchronous submission or a negative error. */
s32 func_0012B740(s32 descriptor, s32 offset, s32 whence) {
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
    FileTransferRequest *request = &D_001A7B40;

    entry = func_0012AB60(descriptor);
    func_0012AFE0(4);
    if (D_00164724[0] == 0 || entry == 0 || (flags = entry->flags) == 0) {
        func_0012B010();
        return -9;
    }
    request->handle = entry->handle;
    request->offsetOrBuffer = offset;
    request->originOrSize = whence;
    /* Seek ends with the descriptor here. The read request places it one word later. */
    request->seekDescriptor = entry - D_001A9040;
    params.maximum = 1;
    params.option = D_001930F0;
    params.initial = 0;
    semaphore = func_00126BA0(&params);
    request->resultAddress = &result;
    request->resultSize = 4;
    request->semaphore = semaphore;
    if (flags & 0x8000) {
        func_00126BE0(D_00164734[0]);
        /* FAKEMATCH: dead store of slot; gcse PRE reuses its high(D_0019DD10) so the lui leads
         * i = 0, and the nested do { } while (0) groups keep the async copy below the call and
         * give async $s2, s $s3 (global.c priority), as in boot_elf func_00123840 */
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
        /* FAKEMATCH: dead stores of slot (flow deletes them): their high(D_001C6A00) and
         * high(D_001C5F40) come before async = 0 for gcse PRE, as in boot_elf func_00123840 */
        slot = (s32 *)D_001A9240;
        slot = D_001A8780;
        async = 0;
    }
    if (func_0012AA70(D_001A9240, 4, 0, &D_001A7B40, 0x1C, D_001A8780, 4, 0, 0, async) < 0) {
        func_00126BB0(semaphore);
        func_0012B010();
        return -11;
    }
    accepted = *(s32 *)((u32)D_001A8780 | 0x20000000);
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
