#ifndef PAL_CONTROL_TARGET_H
#define PAL_CONTROL_TARGET_H

#include "vu0.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x50 - 0x20];
    f32 step;
} ControlTargetVars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0xAC - 0x21];
    ControlTargetVars *vars;
} ControlTarget;

#endif
