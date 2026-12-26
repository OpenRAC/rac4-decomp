/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x24];
    s32 serve;
} RpcClient;
extern void sif_rpc_init(s32);
extern s32 sif_rpc_bind(void *, s32, s32);
extern void kprintf();
extern void debug_print_stub();
extern s32 mtap_set_buffer();
extern s32 mtap_get_module_version(void);
extern void *libc_memset();
extern RpcClient mtap_rpc_client;
extern u8 mtap_dma_buffer[];
extern char str_libmtap_bind_failed[];
extern char str_libmtap_module_version_mismatch[];
extern char str_libmtap_a_mtapman_irx[];

/* from rac3-decomp's func_0012EA38 */
int mtap_init(void)
{
    int i;
    int ver;
    sif_rpc_init(0);
    for (;;) {
        if (sif_rpc_bind(&mtap_rpc_client, 0x80000900, 0) < 0) {
            debug_print_stub(str_libmtap_bind_failed);
            return 0;
        }
        if (mtap_rpc_client.serve != 0) {
            break;
        }
        i = 0x10000;
        while (i--) {
        }
    }
    ver = mtap_get_module_version();
    if ((ver >> 4) != 0x31) {
        kprintf(str_libmtap_module_version_mismatch);
        kprintf(str_libmtap_a_mtapman_irx, 3, 0x10, ver >> 8, ver & 0xFF);
        return 0;
    }
    libc_memset(mtap_dma_buffer, 0, 0x80);
    mtap_set_buffer(mtap_dma_buffer);
    return 1;
}
