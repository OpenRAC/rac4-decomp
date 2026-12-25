#include "common.h"

extern u8 D_0020FF08[];
/* Sets bit 1 of the flag byte for the given index in the table at D_0020FF08. */
s32 func_L01_00633050(s32 index)
{ D_0020FF08[index] |= 2; return (s32)D_0020FF08; }
