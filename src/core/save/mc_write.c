/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"
/* Ported from rac3-decomp's func_0012E168 (src/boot_elf/core/12E050.c, GPL-3.0), the same code in both games. */

extern s32 func_00126BF0(s32);
extern s32 func_00126BC0(s32);
extern s32 sce_sif_call_rpc();
extern int func_00126BC0();
extern int func_00126BF0();
extern s32 sce_sif_call_rpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);
extern int mc_semaphore;
extern u8 D_001AEE40[];
extern s32 mc_semaphore;
extern s32 D_00167BF8[];
extern void mc_rpc_end_callback();
extern s32 D_00167BF8[];
extern s32 mc_semaphore;
extern u8 D_001AEE40[];
extern void mc_rpc_end_callback(void);
extern u8 D_001AEE40[];
extern s32 mc_semaphore;
typedef struct {
    u8 pad0[0x24];
    s32 server;
} McRpcClient;
typedef struct {
    s32 fd;
    u8 pad4[0xC - 4];
    s32 rest;
    u8 pad10[0x14 - 0x10];
    u32 head;
    u8 *tail;
    u8 pad1C[0x20 - 0x1C];
    u8 data[16];
} McWriteRequest;
extern McRpcClient mc_rpc_client;
extern McWriteRequest D_001AD900;
extern u8 D_001AEE40[];
extern s32 mc_semaphore;
extern s32 D_00167BF8[];
extern void func_00126E20(s32);
/* Sends memory card request 6 (write). Bytes before the first 16-byte boundary travel inside the
   request and the rest is read from the buffer by the server. Returns 0 once the request is
   sent, -100 if the server is not bound, -200 if another request holds the semaphore and -91 if
   the call fails. */
s32 mc_write(s32 fd, u8 *buffer, s32 size)
{
    u32 i;
    s32 head_bytes;
    if (mc_rpc_client.server == 0) {
        return -100;
    }
    if (func_00126BF0(mc_semaphore) < 0) {
        return -200;
    }
    D_001AD900.fd = fd;
    if (size < 0x11) {
        D_001AD900.head = size;
        D_001AD900.rest = 0;
        D_001AD900.tail = 0;
    } else {
        {
            u8 *p = buffer - 0x10;
            head_bytes = (u8 *)((u32)(buffer - 1) & ~0xF) - p;
        }
        D_001AD900.head = head_bytes;
        D_001AD900.rest = size - head_bytes;
        D_001AD900.tail = buffer + head_bytes;
    }
    for (i = 0; i < D_001AD900.head; i++) {
        D_001AD900.data[i] = buffer[i];
    }
    func_00126E20(0);
    if (sce_sif_call_rpc(&mc_rpc_client, 6, 1, &D_001AD900, 0x30, D_001AEE40, 4, mc_rpc_end_callback, 0) != 0) {
        func_00126BC0(mc_semaphore);
        return -91;
    }
    D_00167BF8[0] = 6;
    return 0;
}
