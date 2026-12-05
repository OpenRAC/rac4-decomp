#ifndef MENU_BLOCK_BUFFER_H
#define MENU_BLOCK_BUFFER_H

#include "common.h"

typedef struct {
    s32 pending;
    u8 partial[16];
    u32 checksum[16];
    u32 state[16];
} MenuBlockBuffer;

#endif
