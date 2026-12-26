#include "common.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct Type2 Type2;
struct Type2 {
    char _p0[0x8];
    u8 position_joint;
};

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x20];
    u8 state;
    char _p21[0xAC - 0x21];
    Type2 *vars;
    char _pB0[0xB8 - 0xB0];
    Type1 *parent;
};

extern void func_L00_005DE048(void *, s32, void *);
Type1 *ray_flash_spawn(u128, u128, u128, f32, s32);

/* Spawns an effect through `ray_flash_spawn` at a joint of a moby and makes it follow that moby.
   Returns the effect, or NULL when either moby is missing or dead. */
Type1 *ray_flash_spawn_on_joint(Type1 *parent, s32 joint, u128 arg2, u128 arg3, s32 arg4, f32 arg5) {
    u128 pos;
    Type1 *moby;

    if (parent == NULL || parent->state == 0xFE || parent->state == 0xFD) {
        return NULL;
    }
    func_L00_005DE048(parent, joint, &pos);
    moby = ray_flash_spawn(pos, arg2, arg3, arg5, arg4);
    if (moby == NULL || moby->state == 0xFE || moby->state == 0xFD) {
        return NULL;
    }
    moby->vars->position_joint = joint;
    moby->parent = parent;
    return moby;
}
