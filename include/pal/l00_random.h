#ifndef RAC4_PAL_L00_RANDOM_H
#define RAC4_PAL_L00_RANDOM_H

#include "common.h"

extern s32 func_L00_0050CF78(void);
extern s32 func_L00_00559D68(void);

static inline u32 random_byte_from(s32 value)
{
    return (u32)((f32)value / 2147483520.0f * 256.0f);
}

static inline u32 random_byte(void)
{
    return random_byte_from(func_L00_0050CF78());
}

#endif
