#include "common.h"

extern void func_L00_005E0158(void *);
extern void func_L00_005E0808(void *);
extern s32 func_L00_005E3940(void *);
extern void func_L00_005E4118(void *);
extern void func_L00_00678CD0(void *);
extern void func_L00_006959E8(void);
extern void func_L00_00695A20(void);
extern void func_L00_006A9E98(void);
extern void *D_00222478;
extern void *D_00222474;
extern s32 D_1170D0[];
extern s32 D_0021DE10;

/* Startup helper: runs setup calls, then walks two object lists. */
void func_L00_005FEA98(void) {
    u8 *o;
    s32 x;
    void (*fn)(void *);

    func_L00_00678CD0(D_1170D0);
    x = D_0021DE10;
    x = (x != 0 && x < 0x28) ? 0 : 1;
    if (x == 0) {
        func_L00_006A9E98();
    }
    func_L00_006959E8();
    D_00222474 = (void *)func_L00_005E3940(&D_00222478);
    func_L00_00695A20();

    o = (u8 *)D_00222474;
    while (o != 0) {
        if (*(u16 *)(o + 0x34) & 0x40) {
            o = *(u8 **)(o + 0x28);
            continue;
        }
        func_L00_005E0158(o);
        if ((*(u64 *)(o + 0x50) & ((u64)0xA000 << 32)) != ((u64)0x8000 << 30)) {
            o = *(u8 **)(o + 0x28);
            continue;
        }
        if (*(u8 *)(o + 0x31) == 0 && (*(u8 *)(o + 0x55) & 0x40)) {
            o = *(u8 **)(o + 0x28);
            continue;
        }
        func_L00_005E0808(o);
        o = *(u8 **)(o + 0x28);
    }

    o = (u8 *)D_00222474;
    while (o != 0) {
        if (*(s8 *)(o + 0x20) >= 0) {
            fn = *(void (**)(void *))(o + 0xA8);
            if (fn != 0 && !(*(u16 *)(o + 0x34) & 0x2)) {
                fn(o);
            }
            if (!(*(u16 *)(o + 0x34) & 0x4)) {
                func_L00_005E4118(o);
            }
        }
        o = *(u8 **)(o + 0x28);
    }
}
