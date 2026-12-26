/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct DoorVars {
    u8 pad0[0x32E];
    s16 timer;
} DoorVars;

typedef struct DoorObject {
    u8 pad0[0xAC];
    DoorVars *vars;
} DoorObject;

extern f32 moby_compute_anim_time(void *);
extern void moby_joint_world_matrix(void *, s32, vu0_q *);
extern f32 squad_item_get_bonus(s32 selector);
extern void moby_damage_sphere(void *, vu0_q, int, int, float, float, float, int, int);
extern s32 moby_stop_action(void *object, s32 mode, s32 temporary);
extern void moby_release_attack_slot(void *a);

// Message handler: on msg 1, spawns an effect at the moby matrix origin plus its first row when the
// distance is in [14, 19], or sends mode 8 when it is 37 or more; on msg 4, runs `moby_release_attack_slot` once the
// timer has run out. Returns 1.
s32 squad_bot_melee_action_event(DoorObject *o, s32 msg)
{
    DoorVars *vars = o->vars;

    if (msg == 1) {
        f32 dist = moby_compute_anim_time(o);
        if (dist >= 14.0f && dist <= 19.0f) {
            vu0_q mtx[4];
            vu0_q pos;
            moby_joint_world_matrix(o, 0, mtx);
            __asm__("vadd.xyz %0, %1, %2" : "=j"(pos) : "0"(mtx[3]), "j"(mtx[0]));
            moby_damage_sphere(o, pos, 0x800, 0, 0.5f, squad_item_get_bonus(1), 2.0f, 1, 0);
        } else if (dist >= 37.0f) {
            moby_stop_action(o, 8, 0);
        }
    } else if (msg == 4) {
        if (vars->timer <= 0) {
            moby_release_attack_slot(o);
        }
    }
    return 1;
}
