/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0012AEA8 (NTSC-U func_0012AEA8, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

/* libcdvd: init-style RPC bind under the sema (`cdvd_scmd_semaphore`); 2.9-ee-991111 */
typedef struct { u8 pad[0x24]; s32 f24; } Type1;

extern void cd_create_semaphores(void);
extern s32 func_00126BF0(s32);
extern s32 func_00126BC0(s32);
extern void kprintf();
extern s32 cd_scmd_sync(s32);
extern void func_00129D90(s32);
extern s32 func_0012A538(void *, s32, s32);
extern volatile s32 cdvd_scmd_semaphore;
extern s32 cdvd_debug_level;
extern s32 D_00165FD8;
extern s32 D_00166014;
extern Type1 cdvd_scmd_rpc_client;
extern char D_00194958[];
extern char D_00194980[];

/* Prepares a disc S command: takes the S command semaphore without blocking, checks no command
   is running and binds the RPC server (0x80000593) if needed. Returns 1 when the command may be
   sent. */
s32 cd_scmd_precheck(s32 command) {
    cd_create_semaphores();
    if (cdvd_scmd_semaphore != func_00126BF0(cdvd_scmd_semaphore)) {
        if (cdvd_debug_level > 0) {
            kprintf(D_00194958, command, D_00165FD8);
        }
        return 0;
    }
    D_00165FD8 = command;
    if (cd_scmd_sync(1) != 0) {
        func_00126BC0(cdvd_scmd_semaphore);
        return 0;
    }
    func_00129D90(0);
    if (D_00166014 < 0) {
        while (1) {
            s32 i;
            if (func_0012A538(&cdvd_scmd_rpc_client, 0x80000593, 0) < 0) {
                if (cdvd_debug_level > 0) {
                    kprintf(D_00194980);
                }
                i = 0x100000;
                while (--i != -1) {
                }
            } else if (cdvd_scmd_rpc_client.f24 != 0) {
                D_00166014 = 0;
                break;
            } else {
                i = 0x100000;
                while (--i != -1) {
                }
            }
        }
    }
    return 1;
}
