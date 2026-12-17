/* cflags: -mvu0-use-vf0-vf2 */
#include "vu0.h"

extern void func_0046C880(s32, s32, u8 *);

vu0_q func_L01_004A89B0(u8 *arg0) {
    u8 scratch[0x40] __attribute__((aligned(16)));
    u8 *ptr1;

    ptr1 = *(u8 **)(arg0 + 0xAC);
    if (*(u8 *)(ptr1 + 0x674) == 1) {
        return *(vu0_q *)(arg0 + 0xE0);
    }
    func_0046C880(*(s32 *)(ptr1 + 0x6C8), 0, scratch);
    return vu0_neg_xyz(*(vu0_q *)(scratch + 0x10));
}
