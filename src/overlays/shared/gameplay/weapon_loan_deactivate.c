#include "common.h"
#include "names/levels.h"

extern void func_00591BD8(s32, s32, s32);
/* Puts the moby in state 2, which deactivates the weapon loan controller. */
void weapon_loan_deactivate(s32 moby) {
    func_00591BD8(moby, 2, -1);
}
