#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern u8 unlock_flags[];
/* Sets bit 0 of the flag byte for the given index in the table at `unlock_flags`. */
s32 unlock_flags_grant(s32 index)
{ unlock_flags[index] |= 1; return (s32)unlock_flags; }
