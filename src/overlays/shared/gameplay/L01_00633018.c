#include "common.h"
#include "names/resident_data.h"

extern u8 omega_mod_unlock_flags[];
/* Sets the byte for the given index in the table at `omega_mod_unlock_flags` to 1. */
s32 func_L01_00633018(s32 index)
{ omega_mod_unlock_flags[index] = 1; return (s32)omega_mod_unlock_flags; }
