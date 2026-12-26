#include "common.h"
#include "names/levels.h"

extern int ball_damage_pushed_at_joint(void *, int, int, int, int, int, float, float, float);

/* Invoke the same helper for selectors 19, 18 and 17, rereading byte 0x28A each time. */
void combat_bot_apply_joint_damage(void *a)
{
    unsigned char *p = *(unsigned char **)((char *)a + 0xAC);

    ball_damage_pushed_at_joint(a, 19, 2049, 0, 1, 0, 0.5f, p[0x28A], 1.0f);
    ball_damage_pushed_at_joint(a, 18, 2049, 0, 1, 0, 0.5f, p[0x28A], 1.0f);
    ball_damage_pushed_at_joint(a, 17, 2049, 0, 1, 0, 0.5f, p[0x28A], 1.0f);
}
