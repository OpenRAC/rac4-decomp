#include "common.h"
#include "names/game.h"

extern void moby_delete(s32);
extern s32 D_266A88[];

/* Deletes the moby in HUD slot index, if any, and empties the slot. */
void hud_moby_delete(s32 index) {
    s32 *slot = &D_266A88[index];
    if (*slot != 0) {
        moby_delete(*slot);
        *slot = 0;
    }
}
