/* cflags: -O2 -G8 */
#include "common.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x80];
    f32 open_fraction;
    u8 pad84[0x4];
    u8 close_requested;
} JointedArmVars;

typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0x8B];
    JointedArmVars *pvars;
} MobyView;

void jointed_arm_init(MobyView *);
void moby_set_state(MobyView *, s32, s32);
void jointed_arm_bend(MobyView *);
void jointed_arm_update_sound(MobyView *);

/* Updates an arm that opens and closes: the fraction at +0x80 rises or falls by 0.01 a frame as
   requested, and the joints are bent to match. */
void jointed_arm_update(MobyView *moby) {
    JointedArmVars *pvars;

    if (moby->state == 0) {
        jointed_arm_init(moby);
    }

    pvars = moby->pvars;
    switch (moby->state) {
        case 1:
            if (pvars->close_requested == 0) {
                moby_set_state(moby, 2, -1);
            }
            break;
        case 2:
            if (pvars->close_requested == 1) {
                moby_set_state(moby, 4, -1);
            } else {
                pvars->open_fraction += 0.01f;
                if (pvars->open_fraction >= 1.0f) {
                    pvars->open_fraction = 1.0f;
                    moby_set_state(moby, 3, -1);
                }
                jointed_arm_bend(moby);
            }
            break;
        case 3:
            if (pvars->close_requested == 1) {
                moby_set_state(moby, 4, -1);
            }
            break;
        case 4:
            if (pvars->close_requested == 0) {
                moby_set_state(moby, 2, -1);
            } else {
                pvars->open_fraction -= 0.01f;
                if (pvars->open_fraction <= 0.0f) {
                    pvars->open_fraction = 0.0f;
                    moby_set_state(moby, 1, -1);
                }
                jointed_arm_bend(moby);
            }
            break;
    }

    jointed_arm_update_sound(moby);
}
