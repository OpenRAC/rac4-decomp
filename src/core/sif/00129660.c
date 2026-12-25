/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_001218B8 (NTSC-U func_001218B8, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    void *f0;
    void *f4;
    s32 f8;
    void *fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 *f1C;
} SifCmdData;
typedef struct {
    void (*fn)(void *, void *);
    void *arg;
    s32 pad;
} SifCmdHandler;
typedef struct {
    u8 pad0[0xC];
    s32 fC;
    void *f10;
} Type3;
extern s32 D_00164698[];
extern s32 sif_sregs[];
extern s32 D_001A6094[];
extern u8 D_001A5FC0[];
extern u8 D_001A6040[];
extern SifCmdData D_001A6098;
extern SifCmdHandler D_001A60C0[];
extern Type3 D_001A6080;
extern s32 disable_interrupts(void);
extern s32 enable_interrupts(void);
extern void func_00126E20(s32);
extern void func_00126F80(void);
extern s32 func_001268B0(s32, void *, s32);
extern s32 func_00127738(s32);
extern u32 func_00126FB0();
extern s32 func_00126FA0(s32, s32);
extern s32 sceSifSendCmd(s32, s32, s32, s32, s32, s32);
extern void func_00129610();
extern void sif_cmd_set_sreg();
extern void func_00129B98();

/* Initializes the SIF command layer once: sets up buffers, handler tables and software
   registers, installs the DMA interrupt handler, then exchanges buffer addresses with the IOP. */
void func_00129660(void)
{
    s32 i;
    s32 result;

    disable_interrupts();
    if (D_00164698[0] != 0) {
        enable_interrupts();
        return;
    }
    D_00164698[0] = 1;
    D_001A6098.f0 = (void *)((u32)D_001A5FC0 | 0x20000000);
    D_001A6098.f4 = (void *)((u32)D_001A6040 | 0x20000000);
    D_001A6098.f8 = 0;
    D_001A6098.fC = D_001A60C0;
    D_001A6098.f10 = 0x20;
    D_001A6098.f14 = 0;
    D_001A6098.f18 = 0;
    D_001A6098.f1C = sif_sregs;
    for (i = 0; i < 0x20; i++) {
        D_001A60C0[i].fn = 0;
        D_001A60C0[i].arg = 0;
    }
    for (i = 0; i < 0x20; i++) {
        sif_sregs[i] = 0;
    }
    D_001A60C0[0].fn = func_00129610;
    D_001A60C0[1].fn = sif_cmd_set_sreg;
    D_001A60C0[0].arg = &D_001A6098;
    D_001A60C0[1].arg = &D_001A6098;
    enable_interrupts();
    func_00126E20(0);
    if (*(volatile u32 *)0x1000E010 & 0x20) {
        *(volatile u32 *)0x1000E010 = 0x20;
    }
    if (!(*(volatile u32 *)0x1000C000 & 0x100)) {
        func_00126F80();
    }
    D_001A6094[0] = func_001268B0(5, func_00129B98, 0);
    func_00127738(5);
    result = func_00126FB0(0x80000000);
    D_001A6098.f8 = result;
    if (result != 0) {
        D_001A6080.f10 = D_001A5FC0;
        sceSifSendCmd(0x80000000, (s32)&D_001A6080, 0x14, 0, 0, 0);
        return;
    }
    while (!(func_00126FB0(4) & 0x20000)) {
    }
    result = func_00126FB0(2);
    D_001A6098.f8 = result;
    func_00126FA0(0x80000000, result);
    func_00126FA0(0x80000001, (s32)&D_001A6098);
    D_001A6080.f10 = D_001A5FC0;
    D_001A6080.fC = 0;
    sceSifSendCmd(0x80000002, (s32)&D_001A6080, 0x14, 0, 0, 0);
}
