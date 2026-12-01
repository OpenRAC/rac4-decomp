#include "common.h"

typedef struct {
    s32 x[100];
} Blk;

extern Blk D_003DD338;
extern Blk D_003DD4C8;
extern s32 func_0015BA30(s32, Blk *);

s32 func_L00_00777490(s32 arg0, s32 which, Blk *src) {
    if (which == 0) {
        D_003DD338 = *src;
    } else {
        D_003DD4C8 = *src;
    }
    return func_0015BA30(which, src);
}
