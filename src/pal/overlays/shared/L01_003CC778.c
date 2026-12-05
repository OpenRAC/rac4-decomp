#include "common.h"

extern s32 D_0021EC58;
extern s32 D_0021DE98;
extern u8 D_001F8878[];
extern u8 D_0021EC70;
u8 D_00220C10 = 0;
u8 D_00220C11 = 0;

void func_L01_003CC778(void) {
    if (D_0021EC58 < 8) {
        D_00220C10 = 0;
        goto end;
    }
    if (D_001F8878[(D_0021DE98 - 1) % 20 * 0x304 + 0x69] != 0) {
        goto set;
    }
    D_00220C10 = 0;
end:
    D_00220C11 = 0;
    D_0021EC70 = 0;
    return;
set:
    D_0021EC70 = 0;
    D_00220C10 = 1;
    D_00220C11 = 1;
}
