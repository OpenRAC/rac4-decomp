/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    void *pkt;
    s32 rpc_id;
    s32 sema;
    s32 xC;
    s32 x10;
    s32 buff;
    s32 gp;
    void *end_func;
    void *end_param;
    s32 server;
} RpcClient;
typedef struct {
    u8 pad[0x14];
    void *paddr;
    s32 rpc_id;
    void *client;
    s32 rno;
} BindPacket;
typedef struct {
    s32 attr;
    s32 option;
    s32 init_count;
    s32 max_count;
    s32 numWaitThreads;
    void *name;
} SemaphoreParams;
extern u8 sif_rpc_packet_pool[];
extern char str_sce_sifrpc_bind[];
extern BindPacket *get_available_rpc_packet_core(void *);
extern s32 create_sema(SemaphoreParams *);
extern s32 delete_sema(s32);
extern void wait_sema(s32);
extern s32 sceSifSendCmd(s32, s32, s32, s32, s32, s32);
extern void sif_rpc_free_packet_core(BindPacket *);

/* from rac3-decomp's func_00122630 */
s32 sif_rpc_bind(RpcClient *cd, s32 rno, s32 mode) {
    BindPacket *pkt;
    SemaphoreParams sp;
    cd->x10 = 0;
    cd->server = 0;
    pkt = get_available_rpc_packet_core(sif_rpc_packet_pool);
    if (pkt == 0) {
        return -1;
    }
    cd->pkt = pkt;
    cd->rpc_id = pkt->rpc_id;
    pkt->rno = rno;
    pkt->paddr = pkt;
    pkt->client = cd;
    if (!(mode & 1)) {
        sp.option = 1;
        sp.name = str_sce_sifrpc_bind;
        sp.init_count = 0;
        cd->sema = create_sema(&sp);
        if (cd->sema < 0) {
            sif_rpc_free_packet_core(pkt);
            return -3;
        }
        if (sceSifSendCmd(0x80000009, (s32)pkt, 0x40, 0, 0, 0) == 0) {
            sif_rpc_free_packet_core(pkt);
            delete_sema(cd->sema);
            return -2;
        }
        wait_sema(cd->sema);
        delete_sema(cd->sema);
        return 0;
    }
    cd->sema = -1;
    if (sceSifSendCmd(0x80000009, (s32)pkt, 0x40, 0, 0, 0) == 0) {
        sif_rpc_free_packet_core(pkt);
        return -2;
    }
    return 0;
}
