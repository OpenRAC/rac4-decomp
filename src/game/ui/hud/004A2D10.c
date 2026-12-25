#include "common.h"

typedef struct ImageUnpacker ImageUnpacker;
struct ImageUnpacker {
    s32 state;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
};

extern s32 D_003D1440_[];
#define D_003D1440 (D_003D1440_[0])

/* Puts an image unpacker in its idle state with its method table set and no source or
   destination. */
void *func_004A2D10(ImageUnpacker *unpacker) {
    unpacker->state = 1;
    unpacker->f4 = &D_003D1440;
    unpacker->f8 = 0;
    unpacker->fC = 0;
    unpacker->f10 = 0;
    return unpacker;
}
