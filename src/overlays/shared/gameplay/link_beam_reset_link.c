#include "common.h"
#include "names/levels.h"

// Resets pvar+0x84 to -1 and pvar+0x88/+0x8C to 0.

typedef struct LinkBeamVars {
    char _p0[0x84];
    s32 cuboid;
    s32 attachment;
    s32 joint;
} LinkBeamVars;

typedef struct Moby {
    char _p0[0xAC];
    LinkBeamVars *vars;
} Moby;

/* Detaches the beam: sets its cuboid to -1 and clears the attachment and joint. */
void link_beam_reset_link(Moby *moby) {
    LinkBeamVars *vars = moby->vars;

    vars->cuboid = -1;
    vars->joint = 0;
    vars->attachment = 0;
}
