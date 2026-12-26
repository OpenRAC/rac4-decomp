#include "common.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct Obj Obj;
extern void moby_set_state(Obj *object, u8 state, s32 type);

/* Starts the chosen attack state: 0 gives state 19, 1 state 21, 2 state 20. */
void route_trooper_start_attack(Obj *moby, s32 attack_kind)
{
    switch (attack_kind) {
    case 0:
        moby_set_state(moby, 19, -1);
        break;
    case 1:
        moby_set_state(moby, 21, -1);
        break;
    case 2:
        moby_set_state(moby, 20, -1);
        break;
    }
}
