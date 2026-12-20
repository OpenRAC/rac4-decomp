/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "vu0.h"

extern s32 func_00472560(s32 a0);
extern u8 *D_00222DA0;

typedef struct {
    u8 pad[0x390];
    s32 slots[4];
    vu0_q target;
} SlotData;

/* Pick the nearest (or a random near) valid slot entry and copy its position. */
s32 func_L01_004BDBD8(u8 *object)
{
    s32 nearest = -1;
    SlotData *data = *(SlotData **)(object + 0xAC);
    s32 list[4];
    vu0_q spill[2];
    f32 best = 999999.875f;
    s32 count = 0;
    s32 i;
    s32 r;
    s32 close;

    for (i = 0; i < 4; i++) {
        if (data->slots[i] != -1) {
            vu0_q b, pos, a, len, last;
            f32 d;
            list[count++] = i;
            b = *(vu0_q *)(D_00222DA0 + (data->slots[i] << 7) + 0x30);
            pos = *(vu0_q *)(object + 0x10);
            __asm__("vsub.xyz %0, %0, %1" : "=j"(a) : "j"(b), "0"(pos));
            __asm__("vmul.xyzw %0, %0, %0" : "+j"(a));
            __asm__("vaddy.x %0, %0, %0y" : "+j"(a));
            __asm__("vsqrt Q, %0x" : : "j"(a));
            __asm__("sqc2 %0, %1\n\tvwaitq\n\tvaddq.x %0, $vf0, Q"
                    : "=j"(last), "=m"(spill[0]) : "0"(a));
            __asm__("qmfc2.ni %0, %1" : "=r"(len) : "j"(last));
            d = vec_x(len);
            if (!(best <= d)) {
                best = d;
                nearest = i;
            }
            spill[1] = last;
        }
    }
    if (nearest == -1) {
        return 0;
    }
    if (count == 1) {
        data->target = *(vu0_q *)((data->slots[list[0]] << 7) + (u32)D_00222DA0 + 0x30);
        return 1;
    }
    close = 0;
    if (best < 3.0f) {
        close = 1;
    }
    do {
        do {
            r = list[func_00472560(count)];
        } while (r == nearest && close);
        data->target = *(vu0_q *)((data->slots[r] << 7) + (u32)D_00222DA0 + 0x30);
    } while (0);
    return 1;
}
