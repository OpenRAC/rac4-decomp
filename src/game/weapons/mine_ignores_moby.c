#include "common.h"
#include "names/game.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x20];
    s32 f20;
    char _p24[0x98];
    s32 fBC;
};

/* Returns 1 when the moby `moby` is NULL, being removed (state 0xFE or 0xFD) or of class 0x268B or
   0x1099, else 0. */
s32 mine_ignores_moby(Type1 *moby) {
    s16 temp_a0;
    s32 ignored;
    u8 temp_v1;

    ignored = 0;
    if ((moby == NULL) || (temp_v1 = moby->f20, (temp_v1 == 0xFE)) || (temp_v1 == 0xFD) || (temp_a0 = moby->fBC, (temp_a0 == 0x268B)) || (temp_a0 == 0x1099)) {
        ignored = 1;
    }
    return ignored;
}
