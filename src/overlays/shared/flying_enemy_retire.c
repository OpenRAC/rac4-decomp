#include "common.h"
#include "names/levels.h"

extern void moby_set_state_level(void *, int, int);
extern void func_L00_005DD4A0(void *);
extern void encounter_refund_reinforcement(void *);
extern void spawn_link_clear(void *);
extern void moby_pool_release(void *);
extern void moby_unit_disable(void *);

// Set state 0xB (5), release the +0x610 object, run the three update calls and
// clear bit 8 of the flags. Then run `moby_pool_release` when the +0x408 flag is
// clear, or (when flag is zero) switch to state 0xFD with bits 0 and 1 of the
// flags set.
void flying_enemy_retire(void *object, int flag) {
    unsigned char *linked = *(unsigned char **)((char *)object + 0xAC);
    unsigned short flags;
    moby_set_state_level(object, 0xB, 5);
    if (*(void **)(linked + 0x610) != 0) {
        func_L00_005DD4A0(*(void **)(linked + 0x610));
        *(int *)(linked + 0x610) = 0;
    }
    encounter_refund_reinforcement(object);
    spawn_link_clear(object);
    moby_unit_disable(object);
    flags = *(unsigned short *)((char *)object + 0x34) & 0xFEFF;
    *(unsigned short *)((char *)object + 0x34) = flags;
    if (linked[0x408] == 0) {
        moby_pool_release(object);
    } else if (flag == 0) {
        *(unsigned char *)((char *)object + 0x20) = 0xFD;
        *(unsigned short *)((char *)object + 0x34) = flags | 3;
        *(unsigned char *)((char *)object + 0x31) = 0;
    }
}
