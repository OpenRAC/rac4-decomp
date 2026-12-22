#include "common.h"

#include "vu0.h"
extern s32 func_L01_00572B30(u8 *arg0, u8 *arg1, f32 arg3, s32 arg2);
extern s32 func_L01_00573B80(void *o, f32 x, f32 y, f32 z);
extern u8 D_24AFA0[];
extern u8 D_24B080[];

s32 func_L01_004959C8(u8 *arg0, s32 arg1) {
    vu0_q v;
    *(u8 *)(*(s32 *)(arg0 + 0xAC) + 0x482) = 1;
    v = *(vu0_q *)(arg0 + 0x10);
    func_L01_00573B80(D_24B080, vec_x(v), vec_y(v), 2.5f);
    do {
        return func_L01_00572B30(D_24B080, D_24AFA0, *(f32 *)(arg0 + 0x18), arg1);
    } while (0);
}
