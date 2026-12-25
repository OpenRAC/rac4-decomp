#include "common.h"

typedef struct MenuBlockTransform MenuBlockTransform;

struct MenuBlockTransform {
    u32 blockSize;
    u8 pad04[4];
    void (*release)(MenuBlockTransform *transform);
};

extern void func_L00_00545808(MenuBlockTransform *transform);

/* Sets the release handler of a block transform and returns 0. */
s32 func_L00_00544768(MenuBlockTransform *transform)
{
    transform->release = func_L00_00545808;
    return 0;
}
