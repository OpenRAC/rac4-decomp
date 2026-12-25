#include "common.h"



void func_L01_00469288(void *);


/* Action callback: on event 4 runs a handler on the moby; always returns 1. */
s32 func_L01_004699E0(void *moby, s32 event) {
    if (event == 4) {
        func_L01_00469288(moby);
    }
    return 1;
}
