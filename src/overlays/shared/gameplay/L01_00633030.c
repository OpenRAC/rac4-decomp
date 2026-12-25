#include "common.h"

extern u8 D_0020FF08[];
/* Sets bit 0 of the flag byte for the given index in the table at D_0020FF08. */
s32 func_L01_00633030(s32 index)
{ D_0020FF08[index] |= 1; return (s32)D_0020FF08; }
