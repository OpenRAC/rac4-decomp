/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0012B5E8 (NTSC-U func_0012B5E8, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

/* libcdvd: mode command over the CD RPC (sema, bind loop, uncached reply); 2.9-ee-991111 */
typedef struct { u8 pad[0x24]; s32 x24; } Type1;

extern s32 cd_scmd_sync(s32);
extern void func_00129D90(s32);
extern s32 func_0012A538(void *, s32, s32);
extern void kprintf();
extern void func_00129CE0();
extern s32 sce_sif_call_rpc();
extern s32 disable_interrupts(void);
extern void enable_interrupts(void);
extern void cd_create_semaphores(void);
extern s32 func_00126BF0(s32);
extern s32 func_00126BC0(s32);
extern s32 cdvd_debug_level;
extern volatile s32 cdvd_scmd_semaphore;
extern s32 D_00166000;
extern s32 D_00166010;
extern Type1 D_001AD810;
extern s32 D_001AD850;
extern s32 D_001671C0[];
extern char D_001949C8[];
extern char D_001949E0[];
extern char D_00194A00[];

/* Asks the disc server (0x8000059A) whether the drive is ready, passing the mode. Returns the
   reply, or a busy code (6, or -1 for mode 8) if the request cannot be made. */
s32 sce_cd_disk_ready(s32 mode) {
    s32 interrupts_were_on;
    s32 result;

    if (cdvd_debug_level > 0) {
        kprintf(D_001949C8);
    }
    interrupts_were_on = disable_interrupts();
    D_00166000 = 1;
    if (interrupts_were_on) {
        enable_interrupts();
    }
    cd_create_semaphores();
    if (cdvd_scmd_semaphore != func_00126BF0(cdvd_scmd_semaphore)) {
        return 6;
    }
    if (cd_scmd_sync(1) != 0) {
        func_00126BC0(cdvd_scmd_semaphore);
        return mode != 8 ? 6 : -1;
    }
    func_00129D90(0);
    if (D_00166010 < 0) {
        while (1) {
            s32 i;
            if (func_0012A538(&D_001AD810, 0x8000059A, 0) < 0) {
                if (cdvd_debug_level > 0) {
                    kprintf(D_001949E0);
                }
                i = 0x100000;
                while (--i != -1) {
                }
            } else if (D_001AD810.x24 != 0) {
                D_00166010 = 0;
                break;
            } else {
                i = 0x100000;
                while (--i != -1) {
                }
            }
        }
    }
    D_001AD850 = mode;
    func_00129CE0(&D_001AD850, 4);
    if (sce_sif_call_rpc(&D_001AD810, 0, 0, &D_001AD850, 4, D_001671C0, 4, 0, 0) < 0) {
        func_00126BC0(cdvd_scmd_semaphore);
        return mode != 8 ? 6 : -1;
    }
    if (cdvd_debug_level > 0) {
        kprintf(D_00194A00);
    }
    result = *(s32 *)((u32)D_001671C0 | 0x20000000);
    func_00126BC0(cdvd_scmd_semaphore);
    return result;
}
