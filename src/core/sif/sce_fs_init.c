/* cflags: @ee29 -O2 -G0 */
/* Sets up the IOP file RPC: registers the handlers, binds the server and reads back its status. */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct Cb {
    void (*fn)(void *);
    void *arg;
} Cb;

extern s32 disable_interrupts();
extern s32 enable_interrupts();
extern void fs_init_semaphores(void);
extern s32 wait_sema(s32);
extern s32 signal_sema(s32);
extern s32 fs_iob_sema;
extern u8 fs_iob_table[];

typedef struct {
    void (*cb)(void *);
    void *data;
} RpcCb;

typedef struct {
    char b[4];
} W4;

extern RpcCb file_rpc_callback_record;
extern char fs_completion_handler_data[];
extern char fs_rpc_client[];
extern char fs_rpc_receive_buffer[];
extern char file_completion_buffers[];
extern char *fs_init_send_arguments[];
extern char fs_iop_version[];
extern s32 fs_initialized;
extern s32 file_completion_bank_index_enabled[];

void file_event_callback(void *data, Cb *cb);

/* Sets up the IOP file RPC: registers the reply handlers, binds the server, clears the open-file
   table and exchanges version information. Returns 0, or a negative error. */
s32 sceFsInit(void) {
    extern void sif_rpc_init(s32);
    extern s32 disable_interrupts(void);
    extern s32 enable_interrupts(void);
    extern void sif_register_handler();
    extern void file_complete();
    extern void file_event_callback();
    extern s32 sif_rpc_bind();
    extern void fs_init_semaphores(void);
    extern s32 sif_call_rpc_retry();
    s32 r, i;
    char *p;
    W4 version_word;

    RpcCb *callback = &file_rpc_callback_record;
    sif_rpc_init(0);
    file_rpc_callback_record.cb = 0;
    callback->data = 0;
    r = disable_interrupts();
    sif_register_handler(0x80000011, file_complete, fs_completion_handler_data);
    sif_register_handler(0x80000013, file_event_callback, callback);
    if (r != 0) {
        enable_interrupts();
    }
    for (;;) {
        r = sif_rpc_bind(fs_rpc_client, 0x80000001, 0);
        if (r < 0) {
            return -0x16;
        }
        if (*(s32 *)(fs_rpc_client + 0x24) != 0) {
            break;
        }
        for (i = 0x100000; i != -1; i--) {
        }
    }
    fs_init_semaphores();
    wait_sema(fs_iob_sema);
    for (p = (char *)fs_iob_table; p < (char *)fs_iob_table + 0x200; p += 0x10) {
        *(s32 *)(p + 4) = 0;
    }
    signal_sema(fs_iob_sema);
    fs_init_send_arguments[0] = file_completion_buffers;
    fs_init_send_arguments[1] = file_completion_buffers + 0x440;
    r = sif_call_rpc_retry(fs_rpc_client, 0xFF, 0, fs_init_send_arguments, 8, fs_rpc_receive_buffer, 8, 0, 0, 0);
    if (r < 0) {
        return (s32)0xFFFEFFFF;
    }
    *(W4 *)fs_iop_version = *(W4 *)((u32)fs_rpc_receive_buffer | 0x20000000);
    version_word = *(W4 *)((u32)(fs_rpc_receive_buffer + 4) | 0x20000000);
    file_completion_bank_index_enabled[0] = (*(s32 *)&version_word == 2);
    fs_initialized = 1;
    return 0;
}
