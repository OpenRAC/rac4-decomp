#include "common.h"
#include "names/levels.h"

extern void *func_L00_005DEBD0(int, int, int);
extern void spawn_link_release_order(int, void *);
extern void spawn_link_clear(void *);
extern void moby_unit_disable(void *);
extern void func_L00_005DD4A0(void *);
extern void moby_pool_release(void *);
extern void moby_set_state_level(void *, int, int);

// Same sequence as `flyer_die`, but moves to state 0xD.
void creature_23ff_die_and_release(void *object) {
    unsigned char *linked = *(unsigned char **)((char *)object + 0xAC);
    void *callback = func_L00_005DEBD0(0x20ED, 0x12, 8);
    if (callback != 0) ((void (*)(void))(*(void **)((char *)callback + 4)))();
    if (*(int *)(linked + 0x324) != 0 && *(int *)(linked + 0x320) != 0)
        spawn_link_release_order(*(int *)(linked + 0x324), object);
    spawn_link_clear(object);
    moby_unit_disable(object);
    if (linked[0x460] != 0) {
        func_L00_005DD4A0(object);
        return;
    }
    linked[0x48B] = 0;
    moby_pool_release(object);
    moby_set_state_level(object, 0xD, -1);
}
