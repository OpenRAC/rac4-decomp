#include "common.h"

extern s32 func_L02_004C59E8(void *actor);
extern void func_L01_006B1D68(s32, void *, s32, void *);
extern void func_L02_004C9E30(void *);
extern void func_L02_004CA0E8(void *);
extern void func_L02_004CA368(void *);
extern void func_L02_004CAF10(void *, void *);
extern u8 D_003A5E30[];

// Runs the per-frame update steps for an actor, with one optional step gated on its state byte.
void func_L02_004CB1E0(void *moby)
{
    s32 vehicle;
    u8 *pvars;

    pvars = *(u8 **)((u8 *)moby + 0xAC);
    vehicle = *(s32 *)(pvars + 0x170);
    if (func_L02_004C59E8(moby) != 0) {
        func_L02_004CAF10(moby, pvars);
    }
    if (*(u8 *)((u8 *)moby + 0x67) == 9) {
        func_L01_006B1D68(vehicle, moby, 5, D_003A5E30);
    }
    func_L02_004C9E30(moby);
    func_L02_004CA0E8(moby);
    func_L02_004CA368(moby);
}
