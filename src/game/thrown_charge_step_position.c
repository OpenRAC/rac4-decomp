/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct ThrownChargeVars {
    u8 pad0[0x40];
    vu0_q velocity;
    vu0_q previous_position;
    u8 pad60[0x1C];
    s16 f7C;
} ThrownChargeVars;

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    ThrownChargeVars *pvars;
} Moby;

extern void projectile_path_follow_ground(s32 id, vu0_q *dir, s32 a, s32 b);
extern void projectile_offset_down(vu0_q *pos, vu0_q *dir, f32 scale);
extern s16 hero_held_class_id(void *arg0);
extern void platform_carry_point(vu0_q *dst, vu0_q *src, s32 flags);

// Saves obj's position into its child at +0x50, offsets the position by the child's vector at +0x40 (xyz only),
// passes that vector on to `projectile_path_follow_ground` and `projectile_offset_down`, then fixes the position when `hero_held_class_id`(0) is set.
void thrown_charge_step_position(Moby *obj) {
    vu0_q *where = &obj->position;
    ThrownChargeVars *p = obj->pvars;
    vu0_q pos;

    p->previous_position = obj->position;
    __asm__("vadd.xyz %0, %1, %2" : "=j"(pos) : "0"(obj->position), "j"(p->velocity));
    obj->position = pos;
    projectile_path_follow_ground(p->f7C, &p->velocity, 0, 0);
    projectile_offset_down(where, &p->velocity, 0.0033333334f);
    if (hero_held_class_id(0)) {
        platform_carry_point(where, where, 0);
    }
}
