#include "common.h"
#include "names/level_00.h"

s32 func_0061F260(s32);
extern s32 save_dialog_level[];
#define D_30E9D8 (D_003147D8[0])

/* Writes 0x1B to the word `save_dialog_level` and calls func_0061F260 with 12. */
void func_L00_00651610(void) {
    D_30E9D8 = 0x1B;
    func_0061F260(0xC);
}
