#include "common.h"

typedef struct MenuBlockTransform MenuBlockTransform;

struct MenuBlockTransform {
    u32 blockSize;
    u8 pad04[4];
    void (*release)(MenuBlockTransform *transform);
};

extern void func_004094E0(MenuBlockTransform *transform);

s32 func_00408440(MenuBlockTransform *transform)
{
    transform->release = func_004094E0;
    return 0;
}
