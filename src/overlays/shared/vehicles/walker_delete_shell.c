#include "common.h"
#include "names/game.h"
#include "names/levels.h"
s32 moby_delete(s32);                         /* extern */

/* Deletes the shell moby stored at +0x358 of the walker vehicle data, if any, and clears the
   field. */
void walker_delete_shell(void *moby) {
    s32 shell;
    void *vars;

    vars = (*(void **)((u8 *)(moby) + 0xAC));
    shell = (*(s32 *)((u8 *)(vars) + 0x358));
    if (shell != 0) {
        moby_delete(shell);
        (*(s32 *)((u8 *)(vars) + 0x358)) = 0;
    }
}
