/* cflags: -mno-split-addresses */
#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x2318];
    s32 f2318;
};

/* Returns the hero's current weapon (+0x2318), or -1 when it is weapon 1 or 0xD. */
s32 func_L41_00446010(Type1 *hero) {
    s32 weapon;
    s32 result;

    weapon = hero->f2318;
    result = -1;
    if (weapon != 1) {
        result = ((weapon ^ 0xD) != 0) ? weapon : -1;
    }
    return result;
}
