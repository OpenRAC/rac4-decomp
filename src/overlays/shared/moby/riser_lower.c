#include "common.h"
#include "names/levels.h"

typedef struct MobyView MobyView;
struct MobyView {
    char _p0[0x20];
    u8 state;
};

void riser_set_action(void *, s32);


/* In state 2 or 3, applies action 4 through `riser_set_action`. */
void riser_lower(MobyView *moby) {
    if ((u32) (moby->state - 2) < 2U) {
        riser_set_action(moby, 4);
    }
}
