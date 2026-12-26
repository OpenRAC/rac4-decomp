#include "common.h"
#include "names/levels.h"

/* Tail-free wrapper: calls func_00591BD8 with a2 = -1, passing moby and state through. */
extern void func_00591BD8();

/* Changes the moby to a new state, passing -1 as the third argument of the state setter. */
void falling_explosive_set_state(s32 moby, s32 state) {
    func_00591BD8(moby, state, -1);
}
