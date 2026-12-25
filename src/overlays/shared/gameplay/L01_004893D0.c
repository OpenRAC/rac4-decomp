#include "common.h"

// Resets pvar+0x84 to -1 and pvar+0x88/+0x8C to 0.

typedef struct Type2 {
    char _p0[0x84];
    s32 cuboid;
    s32 attachment;
    s32 joint;
} Type2;

typedef struct Type1 {
    char _p0[0xAC];
    Type2 *vars;
} Type1;

/* Detaches the beam: sets its cuboid to -1 and clears the attachment and joint. */
void func_L01_004893D0(Type1 *moby) {
    Type2 *vars = moby->vars;

    vars->cuboid = -1;
    vars->joint = 0;
    vars->attachment = 0;
}
