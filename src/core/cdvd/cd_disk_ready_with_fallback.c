/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0012B800 (NTSC-U func_0012B800, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x24];
    int f24;
    u8 pad28[0x40 - 0x28];
} Type1;
extern int cdvd_debug_level;
extern volatile int cdvd_disk_ready_semaphore;
extern int D_00166000;
extern int D_00166010;
extern char D_001949E0[];
extern char D_00194A00[];
extern char D_00194A18[];
extern Type1 D_001AD810;
extern int D_001AD850;
extern int D_00167A40[];
extern int kprintf();
extern int func_00126BC0();
extern int func_00126BF0();
extern int func_00129D90();
extern void func_00129CE0();
extern int cd_create_semaphores();
extern int sce_cd_disk_ready();
extern int disable_interrupts();
extern int enable_interrupts();
extern s32 func_0012A538(void *, s32, s32);
extern s32 sce_sif_call_rpc();

/* Disk-ready check through RPC server 0x8000059C; if that server does not bind after several
   tries it uses `sce_cd_disk_ready` instead. */
int cd_disk_ready_with_fallback(int mode)
{
    int bind_tries;
    int delay;
    int result;
    int k;

    if (cdvd_debug_level > 0) {
        kprintf(D_00194A18);
    }
    cd_create_semaphores();
    if (cdvd_disk_ready_semaphore != func_00126BF0(cdvd_disk_ready_semaphore)) {
        return mode != 8 ? 6 : -1;
    }
    func_00129D90(0);
    bind_tries = 0;
    if (D_00166010 < 0) {
        for (;;) {
    L1:
        if (func_0012A538(&D_001AD810, 0x8000059C, 0) < 0) {
            if (cdvd_debug_level > 0) {
                kprintf(D_001949E0);
            }
            delay = 0x100000;
            while (delay--) {
            }
            goto L1;
        }
        if (D_001AD810.f24 != 0) {
            D_00166010 = 0;
            break;
        }
        if (bind_tries > 16) {
            func_00126BC0(cdvd_disk_ready_semaphore);
            return sce_cd_disk_ready(mode);
        }
        k = bind_tries + 1;
        delay = 0x100000;
        while (delay--) {
        }
        bind_tries = k;
        }
    }
    result = disable_interrupts();
    D_00166000 = 0;
    if (result) {
        enable_interrupts();
    }
    D_001AD850 = mode;
    func_00129CE0(&D_001AD850, 4);
    if (sce_sif_call_rpc(&D_001AD810, 0, 0, &D_001AD850, 4, D_00167A40, 4, 0, 0) < 0) {
        func_00126BC0(cdvd_disk_ready_semaphore);
        return mode != 8 ? 6 : -1;
    }
    if (cdvd_debug_level > 0) {
        kprintf(D_00194A00);
    }
    result = *(int *)((u32)D_00167A40 | 0x20000000);
    func_00126BC0(cdvd_disk_ready_semaphore);
    return result;
}
