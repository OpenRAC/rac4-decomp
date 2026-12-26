#include "common.h"
#include "names/game.h"

typedef struct { u8 pad[0x1C]; s32 v; } Info;
typedef struct { u8 pad[0x34]; u16 flags; u8 pad36[0xAC - 0x36]; Info *info; } Obj;

/* As `moby_get_linked_moby_vars`, for word 0x1C of the info block. */
s32 moby_get_motion_vars(Obj *moby) {
    if (moby == 0) {
        return 0;
    }
    if (moby->info == 0) {
        return 0;
    }
    if (moby->flags & 0x20) {
        return moby->info->v;
    }
    return 0;
}
