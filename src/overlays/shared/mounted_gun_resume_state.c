/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

typedef struct Type1 Type1;
typedef struct Type2 Type2;
struct Type2 {
    char _p0[0x1CC];
    s32 f1CC;
};
struct Type1 {
    char _p0[0xAC];
    Type2 *fAC;
};

s32 moby_set_state_level(void *, s32, s32);

/* Puts the moby in state 4 when pvar 0x1CC is set and state 5 otherwise, both with animation 2. */
void mounted_gun_resume_state(Type1 *moby) {
    if (moby->fAC->f1CC != -1) {
        moby_set_state_level(moby, 4, 2);
        return;
    }
    moby_set_state_level(moby, 5, 2);
}
