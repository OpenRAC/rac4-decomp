#include "common.h"
#include "names/levels.h"

extern void encounter_refund_reinforcement(void *);
extern void spawn_link_clear(void *);
extern void moby_unit_disable(void *);
extern void moby_set_state_level(void *, int, int);
extern void moby_pool_release(void *);
extern void func_L00_005DD4A0(void *);

// Run the three update calls and set state 0x1B (8), then run `moby_pool_release`
// when the +0x458 flag is clear, or func_L00_005DD4A0 when flag is zero.
void jumping_bot_die(void *object, int flag) {
    unsigned char *linked = *(unsigned char **)((char *)object + 0xAC);
    encounter_refund_reinforcement(object);
    spawn_link_clear(object);
    moby_unit_disable(object);
    moby_set_state_level(object, 0x1B, 8);
    if (linked[0x458] == 0) moby_pool_release(object);
    else if (flag == 0) func_L00_005DD4A0(object);
}
