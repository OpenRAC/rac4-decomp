#include "common.h"
#include "vu0.h"

extern s32 D_265BE0[];
extern s32 D_221444;
__asm__(".extern D_221444, 16");
extern void func_004DD548();

s32 func_0046C590(u8 *obj, u8 *dst) {
    u8 *out = (u8 *)0x70000000;
    u8 *src;
    s32 i;
    s32 *cnt = (s32 *)0x70002000;
    if (dst != 0) out = dst;
    if (obj == 0) goto fail;
    if (*(u8 **)(obj + 0x24) == 0) return 0;
    if ((*(u8 **)(obj + 0x24))[0xF] == 0) goto fail;
    D_265BE0[0] = (s32)obj;
    D_221444 = 1;
    D_265BE0[1] = 0x1000;
    func_004DD548(cnt, 0x2000);
    if (*cnt == 0) {
fail:
        return 0;
    }
    src = (u8 *)0x70002030;
    i = 0;
    while (i < *cnt) {
        if (*(s16 *)src == 0) {
            vu0_q v = *(vu0_q *)(src + 0x10);
            *(vu0_q *)(out + 0x10) = 0;
            src += 0x20;
            *(vu0_q *)out = v;
            out += 0x20;
        } else if (*(s16 *)src == 1) {
            *(vu0_q *)out = *(vu0_q *)(src + 0x10);
            *(vu0_q *)(out + 0x10) = *(vu0_q *)(src + 0x20);
            src += 0x30;
            out += 0x20;
        }
        i++;
    }
    return *cnt;
}
