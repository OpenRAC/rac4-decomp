/* cflags: @ee296 -O2 -G0 */
/*
 * PAL near match. BYTES 71/280 (29 words differ).
 *
 * Callback loads, driver field reads, and setup-block stores have a different schedule. Four address-pair placements differ.
 * The callback argument layout is retained from the tested draft. Reconcile its shared type with the mapped callback definitions before landing.
 * 7/11 checked references match at their offsets; 4 displacement or address-pair differences.
 *
 * Reproduce from the clone root after copying this file:
 * python tools/check_func.py --version pal func_01EA1D30 nonmatching/pal/net/func_01EA1D30.c --diff
 */
#include "common.h"

typedef struct { u8 bytes[8]; } NetAddress;

typedef struct {
    s32 words[10]; void *optional;
    void (*callback1)(s32, NetAddress, s32, s32, s32);
    void (*callback2)(s32, s32, s32);
    void (*callback3)(void);
    s32 reserved;
} NetSetup;

typedef struct {
    u8 pad00[0x6C];
    s32 (*setup)(NetSetup *, void *);
    u8 pad70[0x14];
    s32 f84;
    s32 f88;
    s32 f8C;
    s32 f90;
} NetDriver;

extern NetDriver *D_00167FC0;
extern u8 *D_00167F7C;
extern s32 D_00167FF0;
extern s32 D_00167FF4;
extern u8 D_001B1E28[];
extern void func_0011A518(void *dest, s32 value, s32 size);
extern void func_01EA5618(s32, NetAddress, s32, s32, s32);
extern void func_01EA5688(s32, s32, s32);
extern void func_01EA56D0(void);

/* Initializes the network driver once and records successful setup. */
s32 func_01EA1D30(void)
{
    NetSetup setup;
    NetDriver *driver;
    s32 enable;

    if (D_00167FF0 == 0 && D_00167FC0 != NULL) {
        func_0011A518(&setup, 0, sizeof(setup));
        driver = D_00167FC0; enable = D_00167FF4;
        setup.words[0] = driver->f84;
        setup.words[6] = driver->f88;
        setup.callback1 = func_01EA5618;
        setup.callback2 = func_01EA5688;
        setup.words[7] = driver->f8C;
        setup.callback3 = func_01EA56D0;
        setup.words[1] = 0x100;
        setup.words[8] = driver->f90;
        setup.words[2] = 0x202;
        setup.words[4] = 0x2000;
        setup.words[5] = 0x1E;
        setup.words[3] = 0x2000;
        if (enable) {
            setup.optional = D_001B1E28;
        } else {
            setup.optional = NULL;
        }
        if (D_00167FC0->setup(&setup, D_00167F7C + 0x14) != 0) {
            return 0x25;
        }
        D_00167FF0 = 1;
    }
    return 0;
}
