#include "common.h"

extern void func_00453718(void *, const void *, u32);
extern s32 D_003DB030[];
extern s32 D_1DFD70[];

/* Restores the menu's saved table. */
void func_L00_00751B78(void) {
    func_00453718(D_003DB030, D_1DFD70, 0xF00);
}
