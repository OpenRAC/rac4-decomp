/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 kind, count;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x44];
    u8 f64, f65;
    u8 pad66[0x42];
    void *update_function;
    Vars *pvars;
    u8 padB0[0xC];
    s16 class_id;
} Moby;

extern void team_base_update(Moby *);
extern Moby *moby_spawn(s32, s32);
extern void moby_copy_placement(void *, void *);
extern f32 collision_ground_height(vu0_q, s32, s32, f32, f32);
extern void moby_update_bounds(Moby *);

/* Makes one of these objects on the ground below a point. */
Moby *team_base_spawn(vu0_q position, s32 kind, s32 count) {
    Vars *vars;
    Moby *moby = moby_spawn(0x2075, 0x2A0);

    if (moby != NULL) {
        moby_copy_placement(moby, NULL);
        moby->class_id = 0x266E;
        moby->f64 = 0xF;
        moby->f65 = 0x1E;
        moby->update_function = team_base_update;
        moby->position = vu0_set_z(position, vu0_float_x(collision_ground_height(position, 0, 0, 1.0f, 32.0f) + 0.15f));
        vars = moby->pvars;
        if (vars != NULL) {
            vars->kind = kind;
            vars->count = count;
        }
        moby_update_bounds(moby);
    }
    return moby;
}
