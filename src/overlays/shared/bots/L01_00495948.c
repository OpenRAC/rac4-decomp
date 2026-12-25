#include "common.h"



s32 func_L01_00495330();


/* Action callback: on event 4 calls func_L01_00495330, which ends the attack. Returns 1. */
s32 func_L01_00495948(s32 ignored, s32 event) {
    if (event == 4) {
        func_L01_00495330();
    }
    return 1;
}
