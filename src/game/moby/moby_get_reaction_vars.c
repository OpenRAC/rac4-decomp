#include "common.h"
#include "names/game.h"

typedef struct { u8 pad[0x10]; s32 v; } Info;
typedef struct { u8 pad[0x34]; u16 flags; u8 pad36[0xAC - 0x36]; Info *info; } Obj;

/* With flag 0x20 at +0x34 set, word 0x10 of the object's info block (+0xAC), else 0; 0 for a null object. */
s32 moby_get_reaction_vars(Obj *moby) {
    if (moby == 0) {
        return 0;
    }
    if (moby->flags & 0x20) {
        return moby->info->v;
    }
    return 0;
}
