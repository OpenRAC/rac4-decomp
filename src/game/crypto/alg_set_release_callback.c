#include "common.h"
#include "names/game.h"

typedef struct MenuBlockTransform MenuBlockTransform;

struct MenuBlockTransform {
    u32 blockSize;
    u8 pad04[4];
    void (*release)(MenuBlockTransform *transform);
};

extern void rsa_public_key_free(MenuBlockTransform *transform);

/* Sets the object's release callback to `rsa_public_key_free` and returns 0. */
s32 alg_set_release_callback(MenuBlockTransform *object)
{
    object->release = rsa_public_key_free;
    return 0;
}
