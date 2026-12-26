#include "common.h"
#include "names/pal/levels.h"

void func_00474368(void *object, s32 state, s32 animation);

s32 func_L01_005A72B8(void *, void *);              /* extern */

/* Picks the next action of a moby: from action 0 it goes to 3 or 5 depending on its flags and
   whether it sees a target, and from action 2 back to 1 in some states. */
void moby_choose_action(void *moby) {
    u8 action;
    u8 state;
    void *vars;

    action = (*(u8 *)((s8 *)(moby) + (0x69)));
    vars = (*(void **)((s8 *)(moby) + (0xAC)));
    switch (action) {                              /* irregular */
    case 0:
        if (((*(u8 *)((s8 *)(vars) + (0x632))) == 0) && ((*(s32 *)((s8 *)(vars) + (0x418))) >= 0)) {
            func_00474368(moby, 3, 1);
            return;
        }
        if (func_L01_005A72B8(moby, vars + 0x310) != 0) {
            func_00474368(moby, 5, 2);
            return;
        }
    case 1:
        return;
    case 2:
        if (((*(s32 *)((s8 *)(vars) + (0x334))) < 0) && (state = (*(u8 *)((s8 *)(moby) + (0x20))), ((state == 5) || (state == 7)))) {
            func_00474368(moby, 1, 0);
        }
        break;
    }
}
