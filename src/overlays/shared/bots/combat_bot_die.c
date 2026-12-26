#include "common.h"
#include "names/levels.h"

extern s32 encounter_refund_reinforcement(void *);
extern void spawn_link_clear(void *);
extern void moby_unit_disable(void *);
extern void func_00591BD8(void *, int, int);
extern void moby_pool_release(void *);
extern void func_00586E80(void *);

// Run the three update calls and set state 0x15 (8), then run `moby_pool_release`
// when the +0x458 flag is clear, or func_00586E80 when flag is zero.
void combat_bot_die(void *object, int flag) {
    unsigned char *linked = *(unsigned char **)((char *)object + 0xAC);
    encounter_refund_reinforcement(object);
    spawn_link_clear(object);
    moby_unit_disable(object);
    func_00591BD8(object, 0x15, 8);
    if (linked[0x458] == 0) moby_pool_release(object);
    else if (flag == 0) func_00586E80(object);
}
