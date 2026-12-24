/* cflags: @divpad -O2 -G8 -fopt-stack */
#include "common.h"

extern void func_L00_00707F28(void);
extern void func_L00_0061E1B0(void);
extern void func_00466310(void);
extern void func_00464B60(void);
extern void func_004E7830(s32);
extern s32 func_00138D70(s32);
extern void func_00448960(void);
extern s32 func_00157F98(void);
extern void func_L00_005B2BD0(void);
extern void func_004E7450(u8 *);
extern void func_00448C68(s32);
extern void func_L00_005AEA40(s32);
extern void func_00448788(void);
extern void func_00454338(void);
extern void func_00496A78(s32);
extern void func_L00_005AB748(void);
extern void func_00448D98(void);
extern void func_004E7708(void);
extern void func_004E7688(void);
extern void func_004596E0(void);
extern void func_004597B8(s32);
extern void func_00459430(void);
extern void func_00490878(void);
extern void func_0015ADA8(void);
extern void func_L00_00708258(void);
extern void func_L00_0061E178(void);
extern s32 func_00496928(s32);
extern s32 func_004E0858(void);
extern void func_L00_00774710(s32);

extern u8 D_001170D0[];
extern s32 D_00171D38[];
extern f32 D_002222C8;
extern u8 D_0021E6FA;
extern u64 D_0021DA00;
s32 D_002209A4 = 0;
u8 D_002209A2 = 0;
extern s32 D_002222C4;
extern s32 D_0022218C;
extern s32 D_002233A4;
extern s32 D_0021DDA0;

/* Runs one frame of the menu: draws a step, times the frame from the timer, syncs and swaps the
   buffers, updates pads and sound. */
void func_L00_00707FD0(void) {
    D_002209A4++;
    func_L00_00707F28();
    func_L00_0061E1B0();
    D_002222C4++;
    func_00466310();
    func_00464B60();
    func_004E7830(1);
    D_002222C8 = (f32)*(volatile u32 *)0x10000800 / (D_00171D38[0] != 0 ? 11520.0f : 9600.0f);
    func_00138D70(0);
    D_0021E6FA = 0;
    D_0022218C++;
    func_00448960();
    D_0021DA00 += *(volatile u32 *)0x10000800;
    *(volatile u32 *)0x10000800 = 0;
    D_0021DDA0 = 1;
    func_00157F98();
    func_L00_005B2BD0();
    func_004E7450(D_001170D0);
    func_00448C68(0);
    func_L00_005AEA40(0);
    func_00448788();
    func_00454338();
    func_00496A78(4);
    func_L00_005AB748();
    func_00448D98();
    func_004E7830(1);
    func_004E7708();
    func_004E7688();
    func_004596E0();
    func_004597B8(1);
    func_00459430();
    func_00490878();
    if (D_002209A2) {
        func_0015ADA8();
    }
    func_L00_00708258();
    func_L00_0061E178();
    func_00496928(4);
    func_00496928(0);
    func_004E0858();
    if (D_002209A2 && D_002233A4) {
        func_L00_00774710(D_002233A4);
    }
    D_002209A4--;
}
