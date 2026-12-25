#include "common.h"

extern u8 D_0021DAE8[];
/* Sets the byte for the given index in the table at D_0021DAE8 to 1. */
s32 func_L01_00633018(s32 index)
{ D_0021DAE8[index] = 1; return (s32)D_0021DAE8; }
