#include "common.h"

extern void *D_003D6398[];
extern s32 func_00438D38(void *, void *);

s32 func_00438C90(u32 arg0, void *ctx) {
    if (arg0 < 0x62U) {
        return func_00438D38(D_003D6398[arg0], ctx);
    }
    return -1;
}
