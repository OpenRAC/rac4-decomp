#include "common.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct Obj Obj;
extern void moby_set_state(Obj *object, u8 state, s32 type);

/* Starts attack 0, 1 or 2 by entering state 10, 13 or 15; uses transition 4 unless the moby's
   byte at +0x69 is already 4. */
void combat_bot_start_attack(Obj *moby, s64 attack)
{
    switch (attack) {
    case 0:
        moby_set_state(moby, 10, ((u8 *)moby)[0x69] == 4 ? -1 : 4);
        break;
    case 1:
        moby_set_state(moby, 13, ((u8 *)moby)[0x69] == 4 ? -1 : 4);
        break;
    case 2:
        moby_set_state(moby, 15, ((u8 *)moby)[0x69] == 4 ? -1 : 4);
        break;
    }
}
