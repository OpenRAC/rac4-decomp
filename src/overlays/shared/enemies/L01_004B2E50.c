#include "common.h"

/* Stores 7 in the halfword at 0x74 of the moby. */
void func_L01_004B2E50(char *moby)
{ *(s16 *)(moby+116) = 7; }
