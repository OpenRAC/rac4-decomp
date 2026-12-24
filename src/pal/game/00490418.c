/* C adapted from OpenRAC/rac3-decomp mp_init_controllers. */
#include "common.h"

typedef struct {
    u8 pad0[0x198];
    s32 f198;
    u8 pad19C[0x54C - 0x19C];
    u8 f54C;
    u8 pad54D[3];
    u8 f550;
    u8 pad551[7];
    u8 f558;
    u8 pad559[0x56C - 0x559];
    s32 f56C;
    s32 f570;
    u8 pad574[0x5C0 - 0x574];
} Type1;

extern Type1 D_001EE680[];
extern Type1 *D_0021DE54;
extern Type1 *D_0021DE5C;
extern Type1 *D_0021DE58;
extern void func_0013AEF8(void);
extern s32 func_0013B1D0(s32);
extern s32 func_0013B018(s32);
extern s32 func_0013B0F8(s32);
extern s32 func_0013B628(s32, s32, void *);
extern void func_00490538(Type1 *);
extern s32 func_00511F88(void);

/* Opens both controller ports and their four slots, then picks the default pads. */
void func_00490418(void) {
    s32 taps[2];
    s32 i;
    s32 port;
    s32 slot;
    Type1 *pad;

    func_0013AEF8();
    func_0013B1D0(0);
    func_0013B018(0);
    taps[0] = func_0013B0F8(0);
    func_0013B018(1);
    taps[1] = func_0013B0F8(1);
    for (i = 0; i < 8; i++) {
        pad = &D_001EE680[i];
        port = i >= 4;
        slot = i % 4;
        func_00490538(pad);
        func_0013B628(port, slot, pad);
        pad->f558 = slot;
        pad->f54C = port;
        pad->f198 = 0;
        pad->f550 = taps[port];
        pad->f56C = 0;
        pad->f570 = 0;
    }
    D_0021DE54 = D_001EE680;
    if (func_00511F88() != 0) {
        D_0021DE5C = D_0021DE58 = &D_001EE680[1];
    } else {
        D_0021DE5C = D_0021DE58 = &D_001EE680[4];
    }
}
