#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef int u128 __attribute__((mode(TI)));
extern void moby_joint_world_position_pal(void *, int, u128 *);
extern int moby_damage_sphere(void *, float, u128, int, float, float, int, int, int);

/* PAL: from rac3-decomp's func_L01_004468C8 */
int ball_damage_pushed_at_joint(float x, float y, float z, void *object, int bone, int mode, int first, int second, int third)
{
    u128 vector;
    moby_joint_world_position_pal(object, bone, &vector);
    return moby_damage_sphere(object, x, vector, mode, y, z, first, second, third);
}
