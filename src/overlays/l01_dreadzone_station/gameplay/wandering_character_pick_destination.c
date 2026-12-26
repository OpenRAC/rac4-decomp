/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

extern s32 rand_below(s32 a0);
extern u8 *level_cuboids;

typedef struct {
    u8 pad[0x390];
    s32 slots[4];
    vu0_q target;
} SlotData;

/* Chooses one of the four cuboids listed at pvars +0x390 at random, avoiding the nearest when it
   is within 3 units, and copies its position to the target. Returns 0 when none is listed. */
s32 wandering_character_pick_destination(u8 *moby)
{
    s32 nearest = -1;
    SlotData *vars = *(SlotData **)(moby + 0xAC);
    s32 list[4];
    vu0_q spill[2];
    f32 best = 999999.875f;
    s32 count = 0;
    s32 i;
    s32 pick;
    s32 close;

    for (i = 0; i < 4; i++) {
        if (vars->slots[i] != -1) {
            vu0_q b, pos, a, len, last;
            f32 d;
            list[count++] = i;
            b = *(vu0_q *)(level_cuboids + (vars->slots[i] << 7) + 0x30);
            pos = *(vu0_q *)(moby + 0x10);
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
        vars->target = *(vu0_q *)((vars->slots[list[0]] << 7) + (u32)level_cuboids + 0x30);
        return 1;
    }
    close = 0;
    if (best < 3.0f) {
        close = 1;
    }
    do {
        do {
            pick = list[rand_below(count)];
        } while (pick == nearest && close);
        vars->target = *(vu0_q *)((vars->slots[pick] << 7) + (u32)level_cuboids + 0x30);
    } while (0);
    return 1;
}
