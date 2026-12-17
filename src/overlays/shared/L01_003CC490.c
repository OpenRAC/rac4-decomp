#include "common.h"

extern s32 D_0021EBD8;
extern s32 D_0021DE10;
extern u8 D_001F87F0[];
extern u8 D_0021EBF0;
u8 D_00220C10 = 0;
u8 D_00220C11 = 0;

void func_L01_003CC490(void) {
    if (D_0021EBD8 < 8) {
        D_00220C10 = 0;
        goto end;
    }
    if (D_001F87F0[(D_0021DE10 - 1) % 20 * 0x304 + 0x69] != 0) {
        goto set;
    }
    D_00220C10 = 0;
end:
    D_00220C11 = 0;
    D_0021EBF0 = 0;
    return;
set:
    D_0021EBF0 = 0;
    D_00220C10 = 1;
    D_00220C11 = 1;
}
