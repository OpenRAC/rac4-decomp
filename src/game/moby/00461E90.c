#include "common.h"

typedef struct StreamedMoby StreamedMoby;
struct StreamedMoby {
    char _p0[0x24];
    s32 moby_class;
};

extern s32 D_1DFC84_[];
#define D_1DFC84 (D_1DFC84_[0])

/* Gives a moby the class loaded in the second streamed slot. */
void func_00461E90(StreamedMoby *moby) {
    moby->moby_class = (s32) D_1DFC84;
}
