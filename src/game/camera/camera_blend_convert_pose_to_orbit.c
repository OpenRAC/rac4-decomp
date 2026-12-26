/* cflags: -mvu0-use-vf0-vf2 */
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad0[2];
    u8 f2;
    u8 f3;
    u8 pad4[0x4C];
    vu0_q f50;
    vu0_q f60;
    u8 pad70[0x50];
    vu0_q fC0;
    vu0_q fD0;
    u8 padE0[0x2A0];
} SlotSub;

typedef struct {
    vu0_q f0;
    u8 pad10[0xE0];
    SlotSub fF0;
} Slot;

extern Slot D_00229E40[];

// If slot i's fF0.f2 is 0, sets fF0.fC0 to fF0.f50 (when fF0.f3 is 2: xyz f50 + slot f0, w the slot's f0) and fF0.fD0 to fF0.f60.
void camera_blend_convert_pose_to_orbit(s32 i)
{
    SlotSub *e = &D_00229E40[i].fF0;
    if (e->f2 == 0) {
        vu0_q base = e->f50;
        e->fC0 = base;
        if (e->f3 == 2) {
            vu0_q sum;
            __asm__("vadd.xyz %0, %1, %2" : "=j"(sum) : "0"(D_00229E40[i].f0), "j"(base));
            e->fC0 = sum;
        }
        e->fD0 = e->f60;
    }
}
