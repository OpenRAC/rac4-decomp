#include "common.h"
#include "names/levels.h"

s32 func_005BCAE0(void *, s32, s32);
extern s32 D_00324698[];
#define D_31D100 (D_00324698[0])

/* Clears the 0x14A0 bytes at D_00324698. */
void leaderboard_menus_clear_level(void) {
    func_005BCAE0(&D_31D100, 0, 0x14A0);
}
