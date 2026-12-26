#include "common.h"
#include "names/game.h"

typedef struct Moby Moby;
struct Moby {
    char _p0[0xBC];
    s32 object_class;
};


/* Returns 1 when the moby is of a class that the hero breaks or hits by running into it (0x10E, 0xE7D, 0x1BC3,
   0x2569 or 0x2692), and 0 otherwise or without a moby. */
s32 moby_is_hero_rammable(Moby *moby) {
    s16 object_class;

    if ((moby != NULL) && ((object_class = moby->object_class, (object_class == 0x10E)) || (object_class == 0xE7D) || (object_class == 0x1BC3) || (object_class == 0x2569) || (object_class == 0x2692))) {
        return 1;
    }
    return 0;
}
