#include "common.h"
#include "names/levels.h"

extern void *func_L00_005DEBD0(int, int, int);
extern void spawn_link_release_order(int, void *);
extern void spawn_link_clear(void *);
extern void moby_unit_disable(void *);
extern void func_L00_005DD4A0(void *);
extern void moby_pool_release(void *);
extern void moby_set_state_level(void *, int, int);

/* Runs the class 0x20ED hook and cleanup calls, then removes the object when pvar+0x460 is set,
   else returns it to state 0xF. */
// Per-frame handling shared with `flyer_die`: run the registered callback
// (id 0x20ED), the three update calls, then either run func_L00_005DD4A0 (when
// the +0x460 flag is set) or reset +0x48B and move to a new state (-1). This
// variant moves to state 0xF.
void flyer_die(void *moby) {
    unsigned char *pvars = *(unsigned char **)((char *)moby + 0xAC);
    void *callback = func_L00_005DEBD0(0x20ED, 0x12, 8);
    int value;
    if (callback != 0) ((void (*)(void))(*(void **)((char *)callback + 4)))();
    value = *(int *)(pvars + 0x324);
    pvars[0x4DD] = 0;
    if (value != 0 && *(int *)(pvars + 0x320) != 0) spawn_link_release_order(value, moby);
    spawn_link_clear(moby);
    moby_unit_disable(moby);
    if (pvars[0x460] != 0) func_L00_005DD4A0(moby);
    else {
        pvars[0x48B] = 0;
        moby_pool_release(moby);
        moby_set_state_level(moby, 0xF, -1);
    }
}
