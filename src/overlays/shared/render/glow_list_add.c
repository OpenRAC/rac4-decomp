#include "common.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));

/* Appends a 16-byte position and a 32-bit color to two parallel arrays while fewer than 70
   entries are stored. */
void glow_list_add(u128 *position, s32 *color, u128 *positions, s32 *colors, s32 *count) {
	if (*count < 0x46) {
		positions[*count] = *position;
		colors[*count] = *color;
		*count = *count + 1;
	}
}
