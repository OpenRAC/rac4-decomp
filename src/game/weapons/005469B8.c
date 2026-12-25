#include "common.h"

// Map a value 0-5 and 8 to its code (0 gives 2, 1 gives 5, 2 gives 3, 3 gives
// 4, 4 gives 7, 5 gives 6, 8 gives 1); 6, 7 and anything else give -1.
s32 func_005469B8(s32 index) {
    s32 code = -1;
    switch (index) {
    case 0: code = 2; break;
    case 1: code = 5; break;
    case 2: code = 3; break;
    case 3: code = 4; break;
    case 4: code = 7; break;
    case 5: code = 6; break;
    case 8: code = 1; break;
    case 7: break;
    case 6: break;
    }
    return code;
}
