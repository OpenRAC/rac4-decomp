#include "common.h"
#include "names/game.h"

typedef struct MenuBlockTransform MenuBlockTransform;

struct MenuBlockTransform {
    u32 blockSize;
    u8 pad04[4];
    void (*release)(MenuBlockTransform *transform);
};

extern void func_004094E0(MenuBlockTransform *transform);

/* Sets the object's release callback to func_004094E0 and returns 0. */
s32 alg_set_release_callback(MenuBlockTransform *object)
{
    object->release = func_004094E0;
    return 0;
}
