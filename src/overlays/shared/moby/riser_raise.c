#include "common.h"
#include "names/levels.h"

typedef struct MobyView MobyView;
struct MobyView {
    char _p0[0x20];
    u8 state;
};

void riser_set_action(void *, s32);


/* In state 4 or 1, applies action 2 through `riser_set_action`. */
void riser_raise(MobyView *moby) {
    u8 state;

    state = moby->state;
    if ((state == 4) || (state == 1)) {
        riser_set_action(moby, 2);
    }
}
