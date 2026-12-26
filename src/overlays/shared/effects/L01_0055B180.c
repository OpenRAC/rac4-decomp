#include "common.h"
#include "names/levels.h"

typedef struct SceneObject SceneObject;
extern SceneObject *moby_teleport_with_effect(SceneObject *parent, const void *position,
                                      const void *rotation, u8 mode, u32 first,
                                      u32 second, u32 initial, u32 count,
                                      u32 word8, u32 word9);

/* Forwards to moby_teleport_with_effect, narrowing mode to a byte. */
SceneObject *func_L01_0055B180(SceneObject *parent, const void *position, const void *rotation, u32 mode, u32 first, u32 second, u32 initial, u32 count, u32 word8, u32 word9)
{
    return moby_teleport_with_effect(parent, position, rotation, (u8)mode, first,
                             second, initial, count, word8, word9);
}
