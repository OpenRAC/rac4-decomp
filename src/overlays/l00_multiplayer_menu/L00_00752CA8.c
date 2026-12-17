#include "common.h"

typedef void (*Fn)(u8 *);
extern u8 D_003DB030[];
extern s32 D_0021DE80;
extern void func_L00_00751B48(void);
extern s32 func_0047F568(s32, s32, s32, s32, s32);
extern void func_L00_007647B0(s32);
s32 D_002213B8 = 0;
u8 D_0021F464 = 0;
s32 D_002213D4 = 0;

void func_L00_00752CA8(u8 *arg0) {
    u8 *p = D_003DB030 + D_002213B8 * 0x1E0;

    p[0xDC] = 1;
    if ((p[0x40] & 1) == 0) {
        p[0x2D] = 0;
    }
    func_L00_00751B48();
    D_0021F464 = 0;
    func_0047F568(0x10, 1, 1, 0, 0);
    D_0021DE80 = 6;
    (*(Fn *)(*(u8 **)(arg0 + 0x58) + 0x140))(arg0);
    func_L00_007647B0(0x72);
    D_002213D4 = 0;
}
