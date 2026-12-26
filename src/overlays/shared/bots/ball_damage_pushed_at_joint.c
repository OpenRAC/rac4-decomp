#include "common.h"
#include "names/game.h"
#include "names/levels.h"

typedef int u128_592EB8 __attribute__((mode(TI)));

extern void moby_joint_world_position(void *, int, u128_592EB8 *);
extern int moby_damage_sphere(void *, float, u128_592EB8, int, float, float, int, int, int);

/* from rac3-decomp's func_L01_004468C8 */
int ball_damage_pushed_at_joint(float x, float y, float z, void *object, int bone, int mode, int first, int second, int third)
{
    u128_592EB8 vector;
    moby_joint_world_position(object, bone, &vector);
    return moby_damage_sphere(object, x, vector, mode, y, z, first, second, third);
}
