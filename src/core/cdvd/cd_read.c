/* cflags: @ee29 @eeas -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern volatile int cdvd_ncmd_semaphore; /* volatile: the disc callbacks, from the SIF interrupt */
extern volatile int cdvd_busy; /* volatile: the disc callbacks, from the SIF interrupt */
extern volatile int cd_running_ncmd; /* volatile: the disc callbacks, from the SIF interrupt */
typedef struct { u8 pad[0x24]; s32 server; } CdNormalRpcClient;
extern s32 signal_sema(s32);
extern volatile s32 cdvd_ncmd_semaphore; /* volatile: the disc callbacks, from the SIF interrupt */
extern s32 cdvd_debug_level;
extern CdNormalRpcClient cdvd_ncmd_rpc_client;
extern void sif_write_back_dcache();
extern s32 sce_sif_call_rpc();
extern int cdvd_debug_level;
extern int kprintf();
extern int signal_sema();
typedef struct CdReadRequest {
    s32 firstSector;
    s32 sectors;
    s32 buffer;
    u8 mode[3];
    u8 pad_f;
    void *edges;
    void *result;
} CdReadRequest;
extern volatile s32 cdvd_skip_ready_check_flags; /* volatile: the disc callbacks, from the SIF interrupt */
extern CdReadRequest cd_read_call_packet;
extern u8 cd_read_edge_buffer[];
extern s32 D_00167180;
extern char str_call_cdread_cmd[];
extern char str_cdread_end[];

/* mp_sce_cd_read: Start an asynchronous read of sectors from firstSector into buffer using
 * mode. Return one when submitted or zero on failure. The callback repairs partial cache
 * lines. */
s32 cd_read(s32 firstSector, s32 sectors, s32 buffer, u8 *mode)
{
    extern s32 cd_ncmd_disk_ready();
    extern s32 cd_ncmd_precheck();
    extern void cd_read_end_callback();
    CdReadRequest *request = &cd_read_call_packet;
    s32 bytes;

    if (!(cdvd_skip_ready_check_flags & 1)) {
        if (cd_ncmd_disk_ready() == 6) {
            return 0;
        }
    }
    if (!cd_ncmd_precheck(4)) {
        return 0;
    }
    request->firstSector = firstSector;
    request->sectors = sectors;
    request->buffer = buffer;
    request->mode[0] = mode[0];
    request->mode[1] = mode[1];
    request->mode[2] = mode[2];
    request->edges = cd_read_edge_buffer;
    request->result = &D_00167180;
    /* The data pattern selects 2048, 2328 or 2340 bytes per sector. */
    switch (mode[2]) {
    case 1:
        bytes = sectors * 0x918;
        break;
    case 2:
        bytes = sectors * 0x924;
        break;
    case 0:
    default:
        bytes = sectors << 11;
        break;
    }
    D_00167180 = 0;
    if (!(cdvd_skip_ready_check_flags & 2)) {
        sif_write_back_dcache(buffer, bytes);
    }
    sif_write_back_dcache(cd_read_edge_buffer, 0x90);
    sif_write_back_dcache(request, 0x18);
    sif_write_back_dcache(&D_00167180, 4);
    if (cdvd_debug_level > 0) {
        kprintf(str_call_cdread_cmd);
    }
    cd_running_ncmd = 1;
    cdvd_busy = 1;
    if (sce_sif_call_rpc(&cdvd_ncmd_rpc_client, 1, 1, request, 0x18, 0, 0, cd_read_end_callback, cd_read_edge_buffer) < 0) {
        cd_running_ncmd = 0;
        cdvd_busy = 0;
        signal_sema(cdvd_ncmd_semaphore);
        return 0;
    }
    if (cdvd_debug_level > 0) {
        kprintf(str_cdread_end);
    }
    return 1;
}
