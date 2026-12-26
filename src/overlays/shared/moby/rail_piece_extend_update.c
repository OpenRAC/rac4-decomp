#include "common.h"
#include "names/game.h"
#include "names/levels.h"

extern void func_L05_004F3E38(u8 *);
extern void moby_set_state(u8 *, s32, s32);
extern void rail_piece_update(u8 *);

/* State machine that raises a value at vars+0x14 to 1 or lowers it to 0 by 0.03 a frame,
   following the flag at vars+0x11. */
void rail_piece_extend_update(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);

    switch (*(u8 *)(moby + 0x20)) {
    case 0:
        func_L05_004F3E38(moby);
        break;
    case 1:
        if (*(u8 *)(vars + 0x11) == 0) {
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (*(u8 *)(vars + 0x11) == 1) {
            moby_set_state(moby, 4, -1);
        } else {
            *(f32 *)(vars + 0x14) += 0.03f;
            if (*(f32 *)(vars + 0x14) >= 1.0f) {
                *(f32 *)(vars + 0x14) = 1.0f;
                moby_set_state(moby, 3, -1);
            }
        }
        break;
    case 3:
        if (*(u8 *)(vars + 0x11) == 1) {
            moby_set_state(moby, 4, -1);
        }
        break;
    case 4:
        if (*(u8 *)(vars + 0x11) == 0) {
            moby_set_state(moby, 2, -1);
        } else {
            *(f32 *)(vars + 0x14) -= 0.03f;
            if (*(f32 *)(vars + 0x14) <= 0.0f) {
                *(f32 *)(vars + 0x14) = 0.0f;
                moby_set_state(moby, 1, -1);
            }
        }
        break;
    }

    rail_piece_update(moby);
}
