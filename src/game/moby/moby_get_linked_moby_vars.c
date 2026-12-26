#include "common.h"
#include "names/game.h"

typedef struct { u8 pad[0x38]; s32 word38; } Info;
typedef struct { u8 pad[0x34]; u16 flags; u8 pad36[0xAC - 0x36]; Info *info; } Obj;

/* With flag 0x20 at +0x34 set, word 0x38 of the object's info block (+0xAC), else 0; 0 for a null object or info. */
s32 moby_get_linked_moby_vars(Obj *moby) {
    if (moby == 0) {
        return 0;
    }
    if (moby->info == 0) {
        return 0;
    }
    if (moby->flags & 0x20) {
        return moby->info->word38;
    }
    return 0;
}
