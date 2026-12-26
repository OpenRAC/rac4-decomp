#include "common.h"
#include "names/levels.h"

typedef struct Moby Moby;
struct Moby {
    char _p0[0x20];
    u8 state;
};

void moby_picker_init(void *);


/* Calls `moby_picker_init` while the moby is still in state 0. */
void moby_picker_update(Moby *moby) {
    if (moby->state == 0) {
        moby_picker_init(moby);
    }
}
