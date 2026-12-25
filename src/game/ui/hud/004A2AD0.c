#include "common.h"

typedef struct ImageLoader ImageLoader;
struct ImageLoader {
    s32 state;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
};

extern s32 D_003D1460_[];
#define D_003D1460 (D_003D1460_[0])

/* Puts an image loader in its idle state with its method table set and all fields cleared. */
void *func_004A2AD0(ImageLoader *loader) {
    loader->state = 1;
    loader->f4 = &D_003D1460;
    loader->f8 = 0;
    loader->fC = 0;
    loader->f10 = 0;
    loader->f14 = 0;
    loader->f18 = 0;
    loader->f1C = 0;
    return loader;
}
