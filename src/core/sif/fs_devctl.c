/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    s32 semaphore;
    s32 *result_address;
    s32 result_size;
    char name[0x400];
    u8 input[0x400];
    s32 command;
    u32 input_size;
    s32 output;
    u32 output_size;
} DevctlRequest;

extern s32 fs_initialized[];
extern u8 str_sce_stdio_devctl_sema[];
extern DevctlRequest fs_rpc_send_buffer_short[];
extern u8 fs_rpc_receive_buffer_short[];
extern u8 fs_rpc_client_short[];

extern int create_sema();
extern int delete_sema();
extern void wait_sema(s32);
extern void sif_write_back_dcache(void *, s32);
extern s32 sif_call_rpc_retry(void *client, s32 command, u32 mode, const void *send, s32 sendSize, void *receive, s32 receiveSize, void (*complete)(void *), void *argument, s32 failFast);
extern s32 fs_call_sema_wait();
extern void fs_call_sema_signal(void);
extern void sceFsInit(void);

/* Copies a name and an optional block into the request at `fs_rpc_send_buffer_short`, submits it and returns the reply word or a negative error. */
s32 fs_devctl(u8 *name, s32 command, u8 *input, u32 input_size, s32 output, u32 output_size) {
    s32 sema_params[8];
    s32 result;
    s32 i;
    u32 j;
    s32 semaphore;
    s32 cmd;
    s32 accepted;
    DevctlRequest *p;

    fs_call_sema_wait(0x17);
    p = fs_rpc_send_buffer_short;
    if (fs_initialized[0] == 0) {
        sceFsInit();
    }
    for (i = 0; i < 0x400; i++) {
        if ((p->name[i] = name[i]) == 0) {
            break;
        }
    }
    if (i == 0x400) {
        p->name[0x3FF] = 0;
    }
    if (input_size >= 0x401 || output_size >= 0x401) {
        goto fail;
    }
    if (command == 0x4601) {
        if (*(s32 *)(input + 4) == 0) {
            fs_call_sema_signal();
            return 0;
        }
        if (*(s32 *)(input + 0xC) == 0) {
fail:
            fs_call_sema_signal();
            return -0x16;
        }
    }
    for (j = 0; j < input_size; j++) {
        p->input[j] = input[j];
    }
    p->input_size = input_size;
    sema_params[1] = 1;
    sema_params[5] = (s32)str_sce_stdio_devctl_sema;
    p->command = command;
    sema_params[2] = 0;
    semaphore = create_sema(sema_params);
    p->output_size = output_size;
    p->result_address = &result;
    p->result_size = 4;
    p->output = output;
    p->semaphore = semaphore;
    if (command == 0x4601) {
        cmd = 0x1C;
        sif_write_back_dcache(*(void **)(input + 8), *(s32 *)(input + 4) * *(s32 *)(input + 0xC));
    } else {
        cmd = 0x17;
    }
    sif_write_back_dcache(fs_rpc_send_buffer_short, 0x81C);
    if (sif_call_rpc_retry(fs_rpc_client_short, cmd, 0, fs_rpc_send_buffer_short, 0x81C, fs_rpc_receive_buffer_short, 4, 0, 0, 0) < 0) {
        delete_sema(semaphore);
        fs_call_sema_signal();
        return -0xB;
    }
    accepted = *(s32 *)((u32)fs_rpc_receive_buffer_short | 0x20000000);
    fs_call_sema_signal();
    if (accepted == 0) {
        delete_sema(semaphore);
        return -0xB;
    }
    wait_sema(semaphore);
    delete_sema(semaphore);
    return result;
}
