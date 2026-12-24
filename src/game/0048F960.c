#include "common.h"

typedef struct {
    u8 pad0[0x198];
    s32 f198;
    u8 pad19C[0x54C - 0x19C];
    u8 port;
    u8 pad54D[3];
    u8 multitap;
    u8 pad551[7];
    u8 slot;
    u8 pad559[0x56C - 0x559];
    s32 f56C;
    s32 f570;
    u8 pad574[0x5C0 - 0x574];
} Pad;

extern Pad D_001EE600[];
extern Pad *D_0021DDCC;
extern Pad *D_0021DDD0;
extern Pad *D_0021DDD4;
extern int func_0013AEF8(void);
extern s32 func_0013B1D0(s32);
extern s32 func_0013B018(s32);
extern s32 func_0013B0F8(s32);
extern s32 func_0013B628(s32, s32, Pad *);
extern void func_0048FA80(Pad *);
extern s32 func_00510EB0(void);

/* Initializes controller input: opens the multitap ports and all eight pad ports and clears
   their state. */
void func_0048F960(void)
{
    s32 i;
    s32 port;
    s32 slot;
    s32 multitap_state[2];

    func_0013AEF8();
    func_0013B1D0(0);
    func_0013B018(0);
    multitap_state[0] = func_0013B0F8(0);
    func_0013B018(1);
    multitap_state[1] = func_0013B0F8(1);
    i = 0;
    do {
        port = i > 3;
        slot = i % 4;
        func_0048FA80(&D_001EE600[i]);
        func_0013B628(port, slot, &D_001EE600[i]);
        D_001EE600[i].slot = slot;
        D_001EE600[i].port = port;
        D_001EE600[i].f198 = 0;
        D_001EE600[i].multitap = multitap_state[port];
        D_001EE600[i].f56C = 0;
        D_001EE600[i].f570 = 0;
        i++;
    } while (i < 8);
    D_0021DDCC = D_001EE600;
    if (func_00510EB0()) {
        D_0021DDD4 = D_0021DDD0 = D_001EE600 + 1;
    } else {
        D_0021DDD4 = D_0021DDD0 = D_001EE600 + 4;
    }
}
