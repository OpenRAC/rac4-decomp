#include "common.h"
#include "names/game_data.h"

void func_004537D0(void *, void *, s32);
typedef struct { u8 pad0[0x50]; void *f50; u8 pad54[0x470 - 0x54]; } S_00222500_0037E7D8;
extern S_00222500_0037E7D8 cameras[];
extern u8 D_0022B210[];
extern u8 D_00233F10[];
extern void func_004537D0();

/* from rac3-decomp's func_00382A80 */
void func_0043A3D8(s32 player) {
    s32 temp_s1;
    void *temp_s0;
    void *temp_s2;
    temp_s2 = (player * 0xB0) + D_0022B210;
    { S_00222500_0037E7D8 *p = &cameras[player]; func_004537D0(temp_s2, p->f50, 0xB0); }
    temp_s1 = player * 0x780;
    temp_s0 = temp_s1 + D_00233F10;
    func_004537D0(temp_s0, temp_s1 + (D_00233F10 - 0x500), 0x280);
    (*(void **)((u8 *)(temp_s2) + 0x70)) = temp_s0;
}
