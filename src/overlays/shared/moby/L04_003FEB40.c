/* cflags: -O2 -G8 */
#include "common.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0x80];
    f32 open_fraction;
    u8 pad84[0x4];
    u8 close_requested;
} Sub3FEB40;

typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0x8B];
    Sub3FEB40 *pvars;
} Arg3FEB40;

void func_L04_003FECB8(Arg3FEB40 *);
void match_finish(Arg3FEB40 *, s32, s32);
void func_L04_003FED50(Arg3FEB40 *);
void func_L04_003FEF10(Arg3FEB40 *);

/* Updates an arm that opens and closes: the fraction at +0x80 rises or falls by 0.01 a frame as
   requested, and the joints are bent to match. */
void func_L04_003FEB40(Arg3FEB40 *moby) {
    Sub3FEB40 *pvars;

    if (moby->state == 0) {
        func_L04_003FECB8(moby);
    }

    pvars = moby->pvars;
    switch (moby->state) {
        case 1:
            if (pvars->close_requested == 0) {
                match_finish(moby, 2, -1);
            }
            break;
        case 2:
            if (pvars->close_requested == 1) {
                match_finish(moby, 4, -1);
            } else {
                pvars->open_fraction += 0.01f;
                if (pvars->open_fraction >= 1.0f) {
                    pvars->open_fraction = 1.0f;
                    match_finish(moby, 3, -1);
                }
                func_L04_003FED50(moby);
            }
            break;
        case 3:
            if (pvars->close_requested == 1) {
                match_finish(moby, 4, -1);
            }
            break;
        case 4:
            if (pvars->close_requested == 0) {
                match_finish(moby, 2, -1);
            } else {
                pvars->open_fraction -= 0.01f;
                if (pvars->open_fraction <= 0.0f) {
                    pvars->open_fraction = 0.0f;
                    match_finish(moby, 1, -1);
                }
                func_L04_003FED50(moby);
            }
            break;
    }

    func_L04_003FEF10(moby);
}
