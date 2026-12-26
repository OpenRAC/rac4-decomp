#include "common.h"
#include "names/levels.h"

typedef struct DamageableMoby DamageableMoby;
typedef struct DamageableMobyVars DamageableMobyVars;
struct DamageableMobyVars {
    char _p0[0x280];
    f32 health;
};
struct DamageableMoby {
    char _p0[0xAC];
    DamageableMobyVars *vars;
};

void func_005A85F8(void *, s32, s32);
s32 func_L00_005EB750(void *, s32);
void frame_queue_push(void *);
void func_L00_0066D220(s32, s32, void *);
void moby_set_far_drawing(void *, f32, f32, f32);
void target_list_update(void *);
s32 moby_handle_hit(void *);

/* Per-frame update of a damageable moby: runs its damage step, plays effect 5 if health changed
   but is still above zero, then does the common updates. */
void hover_moby_post_update(DamageableMoby *moby) {
    f32 health;
    f32 old_health;
    DamageableMobyVars *vars;

    vars = moby->vars;
    old_health = vars->health;
    moby_handle_hit(moby);
    health = vars->health;
    if ((health > 0.0f) && (health != old_health)) {
        func_L00_0066D220(5, 0, moby);
    }
    target_list_update(moby);
    frame_queue_push(moby);
    func_L00_005EB750(moby, 0);
    moby_set_far_drawing(moby, 32.0f, -1.0f, 0.0f);
    func_005A85F8(moby, 5, -1);
}
