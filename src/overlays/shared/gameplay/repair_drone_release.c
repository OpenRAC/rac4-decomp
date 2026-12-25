#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern u8 *repair_drone_leader;
extern void func_L00_005CBF20(s32);
extern void func_L00_005DD4A0(void *);
extern void func_L00_00607960(s32);

/* Frees the drone's eight particles and its handle at pvar+4, then puts the leader drone into
   state 5 or removes any other one. */
void repair_drone_release(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0xAC);
    u8 *slot = pvars + 0x20;
    s32 i = 7;
    u8 *owner;

    do {
        s32 value = *(s32 *)slot;
        if (value != 0) {
            func_L00_00607960(value);
            *(s32 *)slot = 0;
        }
        slot += 4;
        i--;
    } while (i >= 0);

    owner = repair_drone_leader;
    if (*(s32 *)(pvars + 4) >= 0) {
        func_L00_005CBF20(*(s32 *)(pvars + 4));
        *(s32 *)(pvars + 4) = -1;
        owner = repair_drone_leader;
    }
    if (owner == moby) {
        moby[0x20] = 5;
    } else {
        func_L00_005DD4A0(moby);
    }
}
