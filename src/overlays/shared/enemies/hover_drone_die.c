#include "common.h"
#include "names/levels.h"

typedef struct Type1 {
    s32 f0;
    void (*f4)(void);
} Type1;
extern void func_L00_005DD4A0(void *);
extern Type1 *func_L00_005DEBD0(s32, s32, s32);
extern s32 encounter_refund_reinforcement(void *);
extern void spawn_link_clear(void *);
extern void moby_pool_release(void *);
extern void moby_set_state_level(void *, s32, s32);
extern void moby_unit_disable(void *);

// Run the common updates, optional callback and state change for this handler.
void hover_drone_die(void *object, s32 flag) {
    u8 *linked = *(u8 **)((u8 *)object + 0xAC);
    Type1 *callback;

    encounter_refund_reinforcement(object);
    spawn_link_clear(object);
    moby_unit_disable(object);
    if (flag == 0) {
        callback = func_L00_005DEBD0(0x20ED, 0x12, 8);
        if (callback != 0) callback->f4();
    }
    moby_set_state_level(object, 0x25, 0xA);
    if (linked[0x458] == 0) moby_pool_release(object);
    else if (flag == 0) func_L00_005DD4A0(object);
}
