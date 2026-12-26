#include "common.h"
#include "names/levels.h"

typedef struct HoverShipShotMoby HoverShipShotMoby;
typedef struct HoverShipShotLifeVars HoverShipShotLifeVars;
struct HoverShipShotLifeVars {
    char _p0[0x40];
    s16 life;
};
struct HoverShipShotMoby {
    char _p0[0xAC];
    HoverShipShotLifeVars *vars;
};
/* Update the observed field through the documented pointer offsets. */

/* Sets the halfword at +0x40 of the shot's private data, its frames of life. */
void hover_ship_shot_set_life(HoverShipShotMoby *shot, s16 frames) {
    shot->vars->life = frames;
}
