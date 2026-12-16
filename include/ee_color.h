#ifndef EE_COLOR_H
#define EE_COLOR_H

#include "common.h"

/* R, G, B and alpha occupy consecutive bytes in EE memory. */
static __inline__ u32 ee_rgb(u8 red, u8 green, u8 blue) {
    return (u32)red | ((u32)green << 8) | ((u32)blue << 16);
}

static __inline__ u32 ee_alpha(u8 alpha) {
    return (u32)alpha << 24;
}

#endif
