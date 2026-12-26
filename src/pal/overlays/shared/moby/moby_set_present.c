/* cflags:  -malign-jumps=3 */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

void sound_stop_moby_voices(int, int);
/* Shows the moby and restores its collision when the flag is set; otherwise hides it, removes
   its collision and calls a helper on it. */
void moby_set_present(void *moby, s32 present) {
    u16 flags;
    void *moby_class;

    if (present != 0) {
        moby_class = (*(void **)((u8 *)(moby) + (0x24)));
        flags = (*(u16 *)((u8 *)(moby) + (0x34))) & 0xFFBE;
        (*(u16 *)((u8 *)(moby) + (0x34))) = flags;
        (*(u16 *)((u8 *)(moby) + (0x34))) = (u16) (flags | ((*(u16 *)((u8 *)(moby_class) + (0x44))) & 0x1000));
        (*(s32 *)((u8 *)(moby) + (0x98))) = (s32) (*(s32 *)((u8 *)(moby_class) + (0x10)));
        return;
    }
    (*(s32 *)((u8 *)(moby) + (0x98))) = 0;
    (*(u16 *)((u8 *)(moby) + (0x34))) = (u16) (((*(u16 *)((u8 *)(moby) + (0x34))) | 0x41) & 0xEFFF);
    sound_stop_moby_voices((s32) moby, 1);
}
