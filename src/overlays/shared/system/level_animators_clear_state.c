#include "common.h"
#include "names/levels.h"

extern void func_005BCAE0(void *p, s32 v, s32 n);
extern s32 D_00222354;

s32 D_0021E9FC = 0;

/* Clears the state of the level's animators. */
void level_animators_clear_state(void) {
    func_005BCAE0(D_00222354, 0, D_0021E9FC);
}
