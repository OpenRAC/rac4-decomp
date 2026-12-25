/* cflags: -O2 -G8 -Wa,-G0 */
#include "common.h"

extern u16 D_00110920[];
extern u8 D_00110930[];
extern u8 D_00100080[];
extern u8 D_00221270[2];
extern u8 D_00265D60[];
extern s32 D_002212F8;
extern s32 D_00221E20;
extern s32 D_00221404[2];
extern s32 D_00221E18[];
extern s32 D_00221E2C;
extern s32 D_00221E3C;
extern s32 D_00221318;
extern s32 D_0021DA34;
extern s32 D_00221310;
extern s32 D_0021DA30;
extern u8 *D_0022144C;
extern s32 D_00221E24;
extern s32 D_00221408;
extern s32 D_00221448;
extern s32 D_00221E34;

extern void func_004E7878(u8 *, s32);
extern void func_004E7450(u8 *);
extern void func_0044DE80(void *, s32, u64, s32);

/* Sets up moby drawing: loads the VU1 program and GS TEST register and resets the frame's drawing pointers. */
void func_0046D198(void) {
    s32 dma;
    s32 used;
    s32 limit;
    s32 early;
    s32 slot;

    func_004E7878(D_00110930, D_00110920[0]);
    D_002212F8 = 6;
    func_004E7450(D_00100080);
    func_0044DE80(D_00221270, 0x47, 0x5360B, 0);
    dma = D_00221E20;
    D_00221404[0] = dma;
    dma += 0x10;
    D_00221448 = 0;
    used = dma - D_00221E18[D_00221E2C];
    D_00221E34 = used;
    early = D_0021DA34;
    slot = D_00221310;
    limit = D_00221E3C;
    if (limit < used) {
        limit = used;
    }
    D_0021DA30 = early;
    D_0022144C = D_00265D60;
    D_00221E24 = D_00221318 - 0x8000;
    D_00221408 = slot;
    D_00221E3C = limit;
    D_00221E20 = dma;
}
