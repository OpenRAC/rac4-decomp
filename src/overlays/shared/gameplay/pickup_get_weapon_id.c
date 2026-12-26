/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

typedef struct Moby Moby;
struct Moby {
    char _p0[0xBC];
    s32 class_id;
};

s32 pickup_class_to_weapon_id(s16);

/* Passes the word at +0xBC of the object, truncated to 16 bits (probably a class id), to another
   function. */
s32 pickup_get_weapon_id(Moby *moby) {
    return pickup_class_to_weapon_id(moby->class_id);
}
