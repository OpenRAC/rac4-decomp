#include "common.h"

extern void *D_003D6398[];
extern s32 func_00438D38(void *, void *);

/* Starts entry 'id' of the table at D_003D6398 (ids below 0x62) through func_00438D38. Returns
   its result, or -1 for a bad id. */
s32 func_00438C90(u32 id, void *ctx) {
    if (id < 0x62U) {
        return func_00438D38(D_003D6398[id], ctx);
    }
    return -1;
}
