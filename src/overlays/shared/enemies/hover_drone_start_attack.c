#include "common.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct Obj Obj;
extern void moby_set_state(Obj *object, u8 state, s32 type);

/* Starts the drone's chosen attack: 0 gives state 7, 1 state 10, 2 state 3, 3 state 15. */
void hover_drone_start_attack(Obj *moby, s64 attack)
{
    switch (attack) {
    case 0:
        moby_set_state(moby, 7, -1);
        break;
    case 1:
        moby_set_state(moby, 10, -1);
        break;
    case 2:
        moby_set_state(moby, 3, 2);
        break;
    case 3:
        moby_set_state(moby, 15, 1);
        break;
    }
}
