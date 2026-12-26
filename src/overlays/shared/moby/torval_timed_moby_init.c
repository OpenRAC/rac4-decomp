#include "common.h"
#include "names/game.h"
#include "names/levels.h"

extern void func_005444C8(void *);
extern void moby_set_state(void *, s32, s32);

/* Converts the seconds at pvars+0x74 to frames, hides the moby's shadow byte at +0x30 and enters
   state 1 when the word at +0x78 is set, else state 2. */
void torval_timed_moby_init(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);

    *(s16 *)(vars + 0x76) = (f32)*(s16 *)(vars + 0x74) * 60.0f;
    func_005444C8(moby);
    moby[0x30] = 0xFF;
    if (*(s32 *)(vars + 0x78) != 0) {
        moby_set_state(moby, 1, -1);
    } else {
        moby_set_state(moby, 2, -1);
    }
}
