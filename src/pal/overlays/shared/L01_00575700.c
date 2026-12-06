#include "common.h"

typedef struct {
    void *f0;
    u8 p4[2];
    u16 f6;
    u8 p8[4];
    u16 fC;
} Type1;

/* Update the buffer pointer and two fields when the destination is present. */
s32 func_L01_00575700(Type1 *arg0, u16 arg1, void *arg2, u16 arg3) {
    if (arg0 == NULL) {
        return 1;
    }
    arg0->f0 = arg2;
    arg0->f6 = arg3;
    arg0->fC = arg1;
    return 1;
}
