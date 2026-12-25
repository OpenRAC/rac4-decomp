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
extern volatile s32 D_00165FE4; /* volatile: the disc callbacks, from the SIF interrupt */
extern volatile s32 cdvd_ncmd_semaphore; /* volatile: the disc callbacks, from the SIF interrupt */
extern volatile s32 cdvd_scmd_semaphore; /* volatile: the disc callbacks, from the SIF interrupt */
extern volatile s32 D_00165FF8; /* volatile: the disc callbacks, from the SIF interrupt */
extern s32 D_00165FFC;
extern s32 D_00166004;
extern s32 D_00166008;
extern s32 D_0016600C;
extern s32 D_00166010;
extern s32 D_00166014;
extern s32 D_00166018;
extern s32 D_0016601C;
extern s32 D_001671C0[];
extern CdInitRpcClient D_001AD7E8;
extern s32 D_001AD840[];
extern char D_00194998[];
extern char D_001949B8[];
extern s32 cd_scmd_sync(s32);
extern void func_00129D90(s32);
extern s32 func_0012A538(void *, s32, s32);
extern void kprintf(const char *, ...);
extern void func_00129CE0(void *, s32);
extern s32 sce_sif_call_rpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);
extern void func_00137058(void);
extern void cd_create_semaphores(void);
extern s32 cd_install_poweroff_handler(void);

/* mp_sce_cd_init: Initialize the disc RPC clients for mode or tear down their synchronization
 * objects for mode 5. Return zero on failure, one normally or two for an older version pair. */
s32 func_001376B0(s32 mode) {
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
    func_00129D90(0);
    D_00165FE4 = 1;
    D_0016600C = -1;
    D_00165FFC = -1;
    D_00166014 = -1;
    D_00166010 = -1;
    D_00166018 = -1;
    D_00166008 = -1;
    D_00165FF8 = 0;
    D_0016601C++;
    while (1) {
        status = func_0012A538(&D_001AD7E8, 0x80000592, 0);
        if (status < 0) {
            if (cdvd_debug_level > 0) {
                kprintf(D_00194998, status, D_0016601C);
            }
            delay = 0x100000;
            do {
                delay--;
            } while (delay != -1);
            continue;
        }
        if (D_001AD7E8.server != 0) {
            D_00166018 = 0;
            D_001AD840[0] = mode;
            func_00129CE0(D_001AD840, 4);
            reply = D_001671C0;
            if (sce_sif_call_rpc(&D_001AD7E8, 0, 0, D_001AD840, 4, reply, 0x10, 0, 0) < 0) {
                D_00165FE4 = 0;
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
    D_00165FE4 = 0;
    switch (mode) {
    case 5:
        if (cdvd_debug_level > 0) {
            kprintf(D_001949B8);
        }
        func_00137058();
        cdvd_ncmd_semaphore = -1;
        cdvd_scmd_semaphore = -1;
        cdvd_callback_semaphore = -1;
        D_00166004 = 0;
        break;
    case 0:
    case 1:
    default:
        cd_create_semaphores();
        cd_install_poweroff_handler();
        D_00166004 = 1;
        break;
    }
    return result;
}
