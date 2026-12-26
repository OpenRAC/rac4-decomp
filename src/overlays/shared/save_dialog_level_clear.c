#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

s32 func_005BCAE0(void *, s32, s32);
extern s32 save_dialog_level[];
#define D_30E9D8 (D_003147D8[0])

/* Clears the 0x18 bytes at `save_dialog_level`. */
void save_dialog_level_clear(void) {
    func_005BCAE0(&D_30E9D8, 0, 0x18);
}
