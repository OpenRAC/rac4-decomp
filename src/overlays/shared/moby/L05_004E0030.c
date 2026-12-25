#include "common.h"

/* Sets the child's flag field to 1 and, if its state field is non-zero, dispatches an event for it. */

typedef struct {
    u8 pad0[0xAC];
    void *fAC;
} Loc1;

typedef struct {
    u8 pad0[0x140];
    s32 occupant;
    u8 pad1[0x14E - 0x144];
    s16 active;
    u8 pad2[0x278 - 0x150];
    s32 link;
} Loc2;

extern void func_L05_004DEB20(void *arg0);
extern void func_00684058(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

/* Runs the turret's setup, sets the flag at vars+0x14E and, if a hero occupies it, notifies the
   linked object. */
void func_L05_004E0030(void *moby) {
    Loc2 *vars;
    s32 occupant;

    vars = (Loc2 *)((Loc1 *)moby)->fAC;
    func_L05_004DEB20(moby);
    vars->active = 1;
    occupant = vars->occupant;
    if (occupant != 0) {
        func_00684058(vars->link, occupant, 1, 0);
    }
}
