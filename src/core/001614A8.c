#include "common.h"

s32 D_0021E020 = -1;
extern u8 D_001722E0_[];

s32 func_001614A8(void) {
    s32 active = D_0021E020 != -1;
    D_001722E0_[0] = active;
    return active;
}
