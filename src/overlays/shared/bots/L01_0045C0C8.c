#include "common.h"



s32 func_L01_0045A690();


/* Action handler: on event 2 calls func_L01_0045A690. Always returns 1. */
s32 func_L01_0045C0C8(s32 moby, s32 event) {
    if (event == 2) {
        func_L01_0045A690();
    }
    return 1;
}
