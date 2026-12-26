/* cflags: -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct Moby {
    u8 p0[0x10];
    vu0_q position;
    u8 p20[0x8C];
    struct MoveState *state;
} Moby;
typedef struct MoveState {
    vu0_q velocity;
    s16 lifetime;
} MoveState;
typedef struct CallbackNode CallbackNode;
extern CallbackNode *D_00222898;
extern void projectile_draw_marker_l05(void *);
extern s32 timer_tick_short(s16 *);
extern void moby_damage_sphere(Moby *, vu0_q, s32, s32, s32, s32, f32, f32, f32);
extern void moby_delete(Moby *);
extern void callback_list_append(CallbackNode **, void (*)(void *), void *);

/* Moves the moby by its velocity; when its lifetime ends it damages a sphere and deletes it,
   otherwise it queues a callback for this frame. */
void projectile_update(Moby *moby)
{
    MoveState *vars = moby->state;
    moby->position = vu0_add_xyz(moby->position, vars->velocity);
    if (timer_tick_short(&vars->lifetime)) {
        moby_damage_sphere(moby, moby->position, 1, 0, 1, 0, 0.5f, 1.0f, 1.0f);
        moby_delete(moby);
    } else {
        callback_list_append(&D_00222898, projectile_draw_marker_l05, moby);
    }
}
