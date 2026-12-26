#include "common.h"
#include "names/levels.h"

extern void drone_init(void);
extern void drone_update(void *);
extern void drone_handle_action(void *);
extern void drone_run_state(void *);
extern void drone_respawn_if_destroyed(void *, int);
extern void drone_tick_clock(void *);
extern void drone_update_hover_height(void *);

// Per-frame update: nothing without a +0xAC block; state 0 runs
// `drone_init` only, other states run the six update calls.
void drone_class_update(void *object) {
    if (*(void **)((char *)object + 0xAC) == 0) return;
    if (*(unsigned char *)((char *)object + 0x20) == 0) {
        drone_init();
        return;
    }
    drone_update(object);
    drone_handle_action(object);
    drone_run_state(object);
    drone_respawn_if_destroyed(object, 1);
    drone_tick_clock(object);
    drone_update_hover_height(object);
}
