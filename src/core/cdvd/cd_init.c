/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 sce_sif_call_rpc();
extern volatile int cdvd_ncmd_semaphore; /* volatile: the disc callbacks, from the SIF interrupt */
typedef struct {
    u8 pad[0x24];
    s32 server;
} CdInitRpcClient;
extern s32 cdvd_debug_level;
extern volatile s32 cdvd_callback_semaphore; /* volatile: the disc callbacks, from the SIF interrupt */
extern volatile s32 cdvd_power_handler_blocked; /* volatile: the disc callbacks, from the SIF interrupt */
extern volatile s32 cdvd_ncmd_semaphore; /* volatile: the disc callbacks, from the SIF interrupt */
extern volatile s32 cdvd_scmd_semaphore; /* volatile: the disc callbacks, from the SIF interrupt */
extern volatile s32 cdvd_skip_ready_check_flags; /* volatile: the disc callbacks, from the SIF interrupt */
extern s32 cdvd_ncmd_bind_state;
extern s32 cd_semaphores_ready;
extern s32 cdvd_poweroff_handler_state;
extern s32 D_0016600C;
extern s32 cdvd_disk_ready_bind_state;
extern s32 cdvd_scmd_bind_state;
extern s32 D_00166018;
extern s32 cd_init_call_count;
extern s32 cd_scmd_reply_buffer[];
extern CdInitRpcClient cd_init_rpc_client;
extern s32 cd_init_request_mode[];
extern char str_libcdvd_bind_err_cd_init[];
extern char str_libcdvd_exit[];
extern s32 cd_scmd_sync(s32);
extern void sif_rpc_init(s32);
extern s32 sif_rpc_bind(void *, s32, s32);
extern void kprintf(const char *, ...);
extern void sif_write_back_dcache(void *, s32);
extern s32 sce_sif_call_rpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);
extern void cd_deinit(void);
extern void cd_create_semaphores(void);
extern s32 cd_install_poweroff_handler(void);

/* mp_sce_cd_init: Initialize the disc RPC clients for mode or tear down their synchronization
 * objects for mode 5. Return zero on failure, one normally or two for an older version pair. */
s32 cd_init(s32 mode) {
    s32 status;
    s32 result;
    s32 delay;
    s32 serverStatus;
    s32 versionA;
    s32 versionB;
    s32 *reply;

    if (cd_scmd_sync(1) != 0) {
        return 0;
    }
    sif_rpc_init(0);
    cdvd_power_handler_blocked = 1;
    D_0016600C = -1;
    cdvd_ncmd_bind_state = -1;
    cdvd_scmd_bind_state = -1;
    cdvd_disk_ready_bind_state = -1;
    D_00166018 = -1;
    cdvd_poweroff_handler_state = -1;
    cdvd_skip_ready_check_flags = 0;
    cd_init_call_count++;
    while (1) {
        status = sif_rpc_bind(&cd_init_rpc_client, 0x80000592, 0);
        if (status < 0) {
            if (cdvd_debug_level > 0) {
                kprintf(str_libcdvd_bind_err_cd_init, status, cd_init_call_count);
            }
            delay = 0x100000;
            do {
                delay--;
            } while (delay != -1);
            continue;
        }
        if (cd_init_rpc_client.server != 0) {
            D_00166018 = 0;
            cd_init_request_mode[0] = mode;
            sif_write_back_dcache(cd_init_request_mode, 4);
            reply = cd_scmd_reply_buffer;
            if (sce_sif_call_rpc(&cd_init_rpc_client, 0, 0, cd_init_request_mode, 4, reply, 0x10, 0, 0) < 0) {
                cdvd_power_handler_blocked = 0;
                return 0;
            }
            break;
        }
        delay = 0x100000;
        do {
            delay--;
        } while (delay != -1);
    }
    versionA = *(s32 *)((u32)&reply[1] | 0x20000000);
    versionB = *(s32 *)((u32)&reply[2] | 0x20000000);
    serverStatus = *(s32 *)((u32)&reply[3] | 0x20000000);
    result = 1;
    /* 0xFE enables diagnostics. Other ordinary replies carry two version words. */
    if (serverStatus != 0xFF) {
        if (serverStatus == 0xFE) {
            cdvd_debug_level = 1;
        } else if (versionA / 256 < 2 || versionB / 256 < 2) {
            result = 2;
        }
    }
    cdvd_power_handler_blocked = 0;
    switch (mode) {
    case 5:
        if (cdvd_debug_level > 0) {
            kprintf(str_libcdvd_exit);
        }
        cd_deinit();
        cdvd_ncmd_semaphore = -1;
        cdvd_scmd_semaphore = -1;
        cdvd_callback_semaphore = -1;
        cd_semaphores_ready = 0;
        break;
    case 0:
    case 1:
    default:
        cd_create_semaphores();
        cd_install_poweroff_handler();
        cd_semaphores_ready = 1;
        break;
    }
    return result;
}
