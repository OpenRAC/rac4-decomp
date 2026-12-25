#include "common.h"



s32 func_L01_004B3830();


/* Action callback: on event 4 (action ended) calls func_L01_004B3830. Always returns 1. */
s32 func_L01_004B3E30(s32 ignored, s32 event) {
    if (event == 4) {
        func_L01_004B3830();
    }
    return 1;
}
