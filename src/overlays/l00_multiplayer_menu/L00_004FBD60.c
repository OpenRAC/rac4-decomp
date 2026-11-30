#include "common.h"

// Return func_004FBD90() for arg0 == 2, else 0.

extern void *func_004FBD90(void);

void *func_L00_004FBD60(s32 arg0) {
    if (arg0 != 2) {
        return NULL;
    }
    return func_004FBD90();
}
