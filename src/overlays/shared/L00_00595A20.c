#include "common.h"

extern s32 D_00171D38[];
extern u8 D_00172160[];
extern s8 D_0023BE91[];
extern s32 D_0021DDB4;
extern s32 D_0021DF60;
s32 D_0021E1D8 = 0;
s32 D_0021E1DC = 0;
extern s32 D_0021E6B4;
extern s32 D_0022218C;
extern s32 func_00138D70(s32);
extern void func_00161CF0(void);
extern void func_00162720(void);
extern void func_0015BBF8(void);
extern void func_004535E0(s32);
extern void func_00490878(void);
extern void func_L00_0059A0B0(void);
extern void func_L00_00676090(void);
extern void func_L00_006772A0(void);

/* Paces the end of a frame: steps a small state machine that waits for the timer, updates loading work and flips. */
void func_L00_00595A20(void) {
    s32 timer = *(volatile s32 *)0x10000800;
    s32 lim;
    s32 done;

    lim = D_00171D38[0] == 1 ? 0x2D00 : D_00171D38[0] == 0 ? 0x2580 : D_00171D38[0] == 2 ? 0x4B00 : 0;
    if (D_00171D38[0] == 2) {
        D_0021E1D8 = 2;
        D_0021E1DC = 0;
    } else if (D_0021E6B4 == 1 && D_0021DF60 == 0x1E) {
        D_0021E1D8 = 2;
        D_0021E1DC = 0;
    } else if (D_0021E1D8 == 0) {
        if (lim < timer) {
            D_0021E1DC = 0;
            D_0021E1D8 = 1;
        }
    } else if (D_0021E1D8 == 1) {
        if (D_0021E1DC >= 2) {
            D_0021E1DC = 0;
            D_0021E1D8 = 2;
        }
    } else if (D_0021E1D8 == 2) {
        if (D_0021E1DC >= 4 && !(lim < timer)) {
            D_0021E1DC = 0;
            D_0021E1D8 = 3;
        }
    } else if (D_0021E1D8 == 3) {
        D_0021E1D8 = 0;
        D_0021E1DC = 0;
    }
    D_0021E1DC++;
    if (D_0021E1D8 == 0) {
        func_00138D70(0);
        D_0022218C++;
    } else if (D_0021E1D8 == 1) {
        D_0022218C++;
    } else if (D_0021E1D8 == 2) {
        done = 0;
        if (lim < timer) {
            D_0021E1DC = 0;
        }
        if (D_0021DDB4 == 0) {
            func_00490878();
            if (D_00171D38[0] != 2) {
                if (D_0021DF60 == 0x1E) {
                    D_00172160[0x1680] = 1;
                    func_00162720();
                    func_0015BBF8();
                }
                func_L00_00676090();
                done = 1;
                D_00172160[0x1680] = 0;
                func_L00_0059A0B0();
                if (D_0021DF60 == 0x1E) {
                    s32 end = D_00171D38[0] != 0 ? 0x5352 : 0x456E;
                    s32 now = *(volatile s32 *)0x10000800;

                    if (now < end) {
                        s32 volume = (end - now) * 127 / 4;
                        s32 i;

                        for (i = 0; i < 4; i++) {
                            func_00161CF0();
                            func_004535E0(volume);
                            if (end < *(volatile s32 *)0x10000800) {
                                break;
                            }
                        }
                    }
                }
            }
        } else if (D_0021DDB4 == 2) {
            if (D_0023BE91[0] == 0) {
                func_00490878();
                func_L00_006772A0();
            }
        }
        if (!done) {
            func_L00_0059A0B0();
        }
        if (D_00171D38[0] == 2 && timer < (s32)((u32)lim >> 1)) {
            func_00138D70(0);
        }
        func_00138D70(0);
        D_0022218C++;
    } else if (D_0021E1D8 == 3) {
        func_00138D70(0);
        func_00138D70(0);
        D_0022218C++;
    }
}
