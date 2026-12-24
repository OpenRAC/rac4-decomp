#include "common.h"

/* Answer of the IOP's sound driver to a read of the disc; the IOP writes it by DMA. */
typedef struct {
    volatile u32 count; /* volatile: the IOP's sound driver */
    s32 pad04[3];
    volatile s32 error; /* volatile: the IOP's sound driver */
} CdState;

extern CdState D_001C1F80;
extern s32 func_00137FB0(void);

s32 D_0021DCB4 = 0;

/* The error of the last read of the disc: the one the sound driver left when it owns the drive, else the drive's own. */
s32 func_00159570(void) {
    if (D_0021DCB4 == 0) {
        return func_00137FB0();
    }
    return D_001C1F80.error;
}
