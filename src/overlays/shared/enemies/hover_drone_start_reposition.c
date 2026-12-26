#include "common.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct Obj Obj;
extern void moby_set_state(Obj *object, u8 state, s32 type);

/* Starts a reposition state: 0 gives state 24, 1 state 28. */
void hover_drone_start_reposition(Obj *moby, s32 kind)
{
    switch (kind) {
    case 0:
        moby_set_state(moby, 24, -1);
        break;
    case 1:
        moby_set_state(moby, 28, -1);
        break;
    }
}
