/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern u8 *D_00167F30;
extern u8 D_1B75D0[];
extern void func_01ECFCD8(void);
extern void func_01ECFD78(void);
extern void func_01ECFE78(void);
extern void func_01ECFF10(void);
extern void func_01ED0018(void);
extern void func_01ED01C0(void);
extern void func_01ED02D8(void);
extern void func_01ED03B8(void);
extern void func_01ED1328(void);
extern void func_01ED14A8(void);
extern void func_01ED1508(void);
extern void func_01ED1570(void);
extern void func_01ED1590(void);
extern void func_01ED1610(void);
extern void func_01ED1718(void);
extern void func_01ED17A8(void);
extern void func_01ED1818(void);
extern void func_01ED1B28(void);
extern void func_01ED1C78(void);
extern void func_01ED1D98(void);
extern void func_01ED2488(void);
extern void func_01ED2538(void);
extern void func_01ED2678(void);
extern void func_01ED2798(void);
extern void func_01ED2808(void);
extern void func_01ED2850(void);
extern void func_01ED2BB8(void);
extern void func_01ED2CA0(void);
extern void func_01ED2DC0(void);

/* Fills the function table at D_1B75D0 and points D_00167F30 at it. */
void func_01ED2E18(void) {
    D_00167F30 = D_1B75D0;
    *(void **)(D_1B75D0 + 0x4) = (void *)func_01ED1328;
    *(void **)(D_1B75D0 + 0x8) = (void *)func_01ED14A8;
    *(void **)(D_1B75D0 + 0xC) = (void *)func_01ED1508;
    *(void **)(D_1B75D0 + 0x18) = (void *)func_01ED1570;
    *(void **)(D_1B75D0 + 0x10) = (void *)func_01ED2488;
    *(void **)(D_1B75D0 + 0x14) = (void *)func_01ED2538;
    *(void **)(D_1B75D0 + 0x1C) = (void *)func_01ED2678;
    *(void **)(D_1B75D0 + 0x20) = (void *)func_01ED2798;
    *(void **)(D_1B75D0 + 0x24) = (void *)func_01ED2808;
    *(void **)(D_1B75D0 + 0x2C) = (void *)func_01ECFCD8;
    *(void **)(D_1B75D0 + 0x30) = (void *)func_01ECFD78;
    *(void **)(D_1B75D0 + 0x34) = (void *)func_01ECFE78;
    *(void **)(D_1B75D0 + 0x38) = (void *)func_01ECFF10;
    *(void **)(D_1B75D0 + 0x3C) = (void *)func_01ED0018;
    *(void **)(D_1B75D0 + 0x40) = (void *)func_01ED01C0;
    *(void **)(D_1B75D0 + 0x44) = (void *)func_01ED02D8;
    *(void **)(D_1B75D0 + 0x48) = (void *)func_01ED1590;
    *(void **)(D_1B75D0 + 0x4C) = (void *)func_01ED1610;
    *(void **)(D_1B75D0 + 0x50) = (void *)func_01ED1718;
    *(void **)(D_1B75D0 + 0x54) = (void *)func_01ED17A8;
    *(void **)(D_1B75D0 + 0x58) = (void *)func_01ED1818;
    *(void **)(D_1B75D0 + 0x5C) = (void *)func_01ED1B28;
    *(void **)(D_1B75D0 + 0x60) = (void *)func_01ED1C78;
    *(void **)(D_1B75D0 + 0x70) = (void *)func_01ED2850;
    *(void **)(D_1B75D0 + 0x28) = (void *)func_01ED1D98;
    *(void **)(D_1B75D0 + 0x64) = (void *)func_01ED2BB8;
    *(void **)(D_1B75D0 + 0x68) = (void *)func_01ED2CA0;
    *(void **)(D_1B75D0 + 0x6C) = (void *)func_01ED2DC0;
    *(void **)(D_1B75D0 + 0x0) = (void *)func_01ED03B8;
}
