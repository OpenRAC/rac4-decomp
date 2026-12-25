/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    s32 f0;
    s32 *f4;
    s32 f8;
    char fC[0x400];
    u8 f40C[0x400];
    s32 f80C;
    u32 f810;
    s32 f814;
    u32 f818;
} Type1;

extern s32 fs_initialized[];
extern u8 D_00193288[];
extern Type1 D_1A7B40[];
extern u8 D_1A8780[];
extern u8 D_1A9240[];

extern int func_00126BA0();
extern int func_00126BB0();
extern void func_00126BE0(s32);
extern void func_00129CE0(void *, s32);
extern s32 sif_call_rpc_retry(void *client, s32 command, u32 mode, const void *send, s32 sendSize, void *receive, s32 receiveSize, void (*complete)(void *), void *argument, s32 failFast);
extern s32 fs_call_sema_wait();
extern void func_0012B010(void);
extern void sceFsInit(void);

/* Copies a name and an optional block into the request at D_1A7B40, submits it and returns the reply word or a negative error. */
s32 func_0012BF10(u8 *name, s32 command, u8 *input, u32 input_size, s32 output, u32 output_size) {
    s32 sema_params[8];
    s32 result;
    s32 i;
    u32 j;
    s32 semaphore;
    s32 cmd;
    s32 accepted;
    Type1 *p;

    fs_call_sema_wait(0x17);
    p = D_1A7B40;
    if (fs_initialized[0] == 0) {
        sceFsInit();
    }
    for (i = 0; i < 0x400; i++) {
        if ((p->fC[i] = name[i]) == 0) {
            break;
        }
    }
    if (i == 0x400) {
        p->fC[0x3FF] = 0;
    }
    if (input_size >= 0x401 || output_size >= 0x401) {
        goto fail;
    }
    if (command == 0x4601) {
        if (*(s32 *)(input + 4) == 0) {
            func_0012B010();
            return 0;
        }
        if (*(s32 *)(input + 0xC) == 0) {
fail:
            func_0012B010();
            return -0x16;
        }
    }
    for (j = 0; j < input_size; j++) {
        p->f40C[j] = input[j];
    }
    p->f810 = input_size;
    sema_params[1] = 1;
    sema_params[5] = (s32)D_00193288;
    p->f80C = command;
    sema_params[2] = 0;
    semaphore = func_00126BA0(sema_params);
    p->f818 = output_size;
    p->f4 = &result;
    p->f8 = 4;
    p->f814 = output;
    p->f0 = semaphore;
    if (command == 0x4601) {
        cmd = 0x1C;
        func_00129CE0(*(void **)(input + 8), *(s32 *)(input + 4) * *(s32 *)(input + 0xC));
    } else {
        cmd = 0x17;
    }
    func_00129CE0(D_1A7B40, 0x81C);
    if (sif_call_rpc_retry(D_1A9240, cmd, 0, D_1A7B40, 0x81C, D_1A8780, 4, 0, 0, 0) < 0) {
        func_00126BB0(semaphore);
        func_0012B010();
        return -0xB;
    }
    accepted = *(s32 *)((u32)D_1A8780 | 0x20000000);
    func_0012B010();
    if (accepted == 0) {
        func_00126BB0(semaphore);
        return -0xB;
    }
    func_00126BE0(semaphore);
    func_00126BB0(semaphore);
    return result;
}
