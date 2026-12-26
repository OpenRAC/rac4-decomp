#include "common.h"
#include "names/levels.h"

extern void hover_moby_init(void);
extern void hover_moby_post_update(void *);
extern void moby_choose_action(void *);
extern void flying_enemy_update(void *);
extern void func_004AD698(void *, int);
extern void moby_advance_state_timer(void *);
extern void vehicle_hold_above_floor(void *);

// Per-frame update: nothing without a +0xAC block; state 0 runs
// `hover_moby_init` only, other states run the six update calls.
void hover_enemy_update(void *object) {
    if (*(void **)((char *)object + 0xAC) == 0) return;
    if (*(unsigned char *)((char *)object + 0x20) == 0) {
        hover_moby_init();
        return;
    }
    hover_moby_post_update(object);
    moby_choose_action(object);
    flying_enemy_update(object);
    func_004AD698(object, 1);
    moby_advance_state_timer(object);
    vehicle_hold_above_floor(object);
}
