#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

s32 func_005BCAE0(void *, s32, s32);
extern s32 results_menus_level[];
#define D_31D100 (D_00322F00[0])

/* Clears the 0x14A0 bytes at `results_menus_level`. */
void results_menus_clear_level(void) {
    func_005BCAE0(&D_31D100, 0, 0x14A0);
}
