/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad000[0x289];
    u8 damage;
    u8 pad28A[0x86];
    vu0_q aim;
} Vars;

typedef struct Moby {
    u8 pad00[0xA8];
    void (*update)(struct Moby *);
    Vars *vars;
} Moby;

extern void moby_joint_world_position_pal(Moby *, s32, vu0_q *);
extern f32 difficulty_scale_value(f32);
extern Moby *func_L01_004AD380(Moby *, vu0_q *, vu0_q *, s32, f32);

/* On the second event of its animation an object fires a shot from its first joint at the place it aims at. */
s32 flying_enemy_fire_anim_callback(Moby *moby, s32 event) {
    if (event == 2) {
        Vars *vars = moby->vars;
        vu0_q from, way;
        Moby *shot;

        moby_joint_world_position_pal(moby, 0, &from);
        way = vu0_sub_xyz(vars->aim, from);
        way = vu0_resize_at(&way, difficulty_scale_value(1.2f));
        shot = func_L01_004AD380(moby, &way, &from, 0, vars->damage);
        if (shot && shot->update) {
            shot->update(shot);
        }
    }
    return 1;
}
