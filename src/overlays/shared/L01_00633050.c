#include "common.h"
#include "names/resident_data.h"

extern u8 unlock_flags[];
/* Sets bit 1 of the flag byte for the given index in the table at `unlock_flags`. */
s32 func_L01_00633050(s32 index)
{ unlock_flags[index] |= 2; return (s32)unlock_flags; }
