/* cflags: -fno-cse-follow-jumps */
#include "common.h"

typedef struct {
    u8 pad00[0x3C];
    u32 mask3C;
} PalMaskState;

extern u8 *D_L00_0021DFE8;
extern void *D_0021DFF0;

extern s32 D_0021E694;

/* Check the global enable state and the object's mode. */
s32 func_L41_004464B8(void *arg0)
{
    s32 mode = D_0021E694;
    s32 result;
    if (mode != 1 || ((u8 *)D_0021DFF0)[0x32] == 0) {
        return 0;
    }
    result = mode;
    if (arg0 == NULL) {
        result = 0;
        return result;
    }
    if (*(s32 *)((u8 *)arg0 + 0x2F14) != 1) {
        result = 0;
    }
    return result;
}
