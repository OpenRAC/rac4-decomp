#include "common.h"
#include "names/levels.h"
extern void func_L05_003E3F00(void);
extern void func_L01_00591BD8(u8 *, s32, s32);
/* Initializes a lift: clears its speed, direction and pulse angle, marks it as having no sound,
   and places its attached parts. */
void lift_init(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    *(s32 *)(vars + 0xB0) = 0;
    vars[0xBC] = 0;
    *(s32 *)(vars + 0xB8) = 0;
    *(s32 *)(vars + 0xB4) = -1;
    func_L05_003E3F00();
    func_L01_00591BD8(moby, 4, 1);
    vars[0xBD] = 1;
}
