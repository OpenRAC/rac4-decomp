#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct Type1 Type1;
struct Type1 {
    u32 f0;
    u32 f4;
    char pad8[4];
    s32 fC;
    char pad10[0x22];
    u8 f32;
    u8 f33;
    char pad34[1];
    u8 f35;
    char pad36[0xCE];
    f32 f104;
};

extern s32 moby_get_motion_vars(void *);
extern s32 moby_get_reaction_vars(void *);
extern s32 moby_stop_action(void *object, s32 mode, s32 temporary);

/* Moves the object's record up to a stronger reaction level if its state and flags allow it;
   returns 1 when the level was taken. */
s32 moby_raise_reaction_level(void *moby, s32 level) {
    Type1 *e;

    e = (Type1 *)moby_get_motion_vars(moby);
    if (e == NULL) {
        return 0;
    }
    if (moby_get_reaction_vars(moby) == 0) {
        return 0;
    }
    if ((e->f0 & 0x40) == 0) {
        return 0;
    }
    if (e->f4 & 0x80) {
        return 0;
    }
    if (e->f32 >= level) {
        return 0;
    }
    if (level < 5 && e->f104 <= 0.0f) {
        return 0;
    }
    if (level == 4 && (e->f4 & 0xE000) == 0) {
        return 0;
    }
    if (level == 3 && (e->f4 & 0x6000) == 0) {
        return 0;
    }
    if (level == 2 && (e->f4 & 0x2000) == 0) {
        return 0;
    }
    if (e->f33 != 0) {
        moby_stop_action(moby, e->f33, 1);
    }
    e->f32 = level;
    e->fC = 1;
    e->f35 = 0;
    return 1;
}
