/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "vu0.h"
#include "pal/object_callback.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct MoverVars {
    vu0_q velocity;
    s16 timer;
} MoverVars;

typedef struct MoverObject {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    MoverVars *vars;
} MoverObject;

extern PalObjectCallbackNode *D_L01_00222B98;
extern s32 timer_tick_short(s16 *);
extern void moby_damage_sphere(void *, vu0_q, int, int, float, float, float, int, int);
extern void moby_delete(void *);
extern void projectile_draw_marker_l05(void *);

/* Moves the object by its velocity; when the timer runs out, spawns the effect and releases it, else queues `projectile_draw_marker_l05`. */
void projectile_update(MoverObject *o)
{
    MoverVars *vars = o->vars;
    vu0_q pos;

    __asm__("vadd.xyz %0, %1, %2" : "=j"(pos) : "0"(o->position), "j"(vars->velocity));
    o->position = pos;
    if (timer_tick_short(&vars->timer) != 0) {
        moby_damage_sphere(o, o->position, 1, 0, 0.5f, 1.0f, 1.0f, 1, 0);
        moby_delete(o);
    } else {
        callback_list_append(&D_L01_00222B98, projectile_draw_marker_l05, o);
    }
}
