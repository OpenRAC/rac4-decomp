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
extern s32 func_00126BE0(s32);
extern s32 func_00126BC0(s32);
extern s32 fs_iob_sema;
extern u8 fs_iob_table[];

typedef struct {
    void (*cb)(void *);
    void *data;
} RpcCb;

typedef struct {
    char b[4];
} W4;

extern RpcCb D_001A92C0;
extern char D_001A9280[];
extern char fs_rpc_client[];
extern char fs_rpc_receive_buffer[];
extern char D_001A87C0[];
extern char *D_001A7B00[];
extern char D_001A9268[];
extern s32 fs_initialized;
extern s32 D_00164728[];

void func_0012B020(void *data, Cb *cb);

/* Sets up the IOP file RPC: registers the reply handlers, binds the server, clears the open-file
   table and exchanges version information. Returns 0, or a negative error. */
s32 sceFsInit(void) {
    extern void func_00129D90(s32);
    extern s32 disable_interrupts(void);
    extern s32 enable_interrupts(void);
    extern void func_00129918();
    extern void func_0012ABD0();
    extern void func_0012B020();
    extern s32 func_0012A538();
    extern void fs_init_semaphores(void);
    extern s32 sif_call_rpc_retry();
    s32 r, i;
    char *p;
    W4 version_word;

    RpcCb *callback = &D_001A92C0;
    func_00129D90(0);
    D_001A92C0.cb = 0;
    callback->data = 0;
    r = disable_interrupts();
    func_00129918(0x80000011, func_0012ABD0, D_001A9280);
    func_00129918(0x80000013, func_0012B020, callback);
    if (r != 0) {
        enable_interrupts();
    }
    for (;;) {
        r = func_0012A538(fs_rpc_client, 0x80000001, 0);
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
    func_00126BE0(fs_iob_sema);
    for (p = (char *)fs_iob_table; p < (char *)fs_iob_table + 0x200; p += 0x10) {
        *(s32 *)(p + 4) = 0;
    }
    func_00126BC0(fs_iob_sema);
    D_001A7B00[0] = D_001A87C0;
    D_001A7B00[1] = D_001A87C0 + 0x440;
    r = sif_call_rpc_retry(fs_rpc_client, 0xFF, 0, D_001A7B00, 8, fs_rpc_receive_buffer, 8, 0, 0, 0);
    if (r < 0) {
        return (s32)0xFFFEFFFF;
    }
    *(W4 *)D_001A9268 = *(W4 *)((u32)fs_rpc_receive_buffer | 0x20000000);
    version_word = *(W4 *)((u32)(fs_rpc_receive_buffer + 4) | 0x20000000);
    D_00164728[0] = (*(s32 *)&version_word == 2);
    fs_initialized = 1;
    return 0;
}
