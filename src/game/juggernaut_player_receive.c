#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void copy_aligned(void *arg0, s32 arg1, s32 arg2);
extern s32 juggernaut_player;

/* Reads one byte from the fourth argument and stores its low 4 bits in `juggernaut_player`, or -1 if the
   byte is 0xFF. Returns 1. */
s32 juggernaut_player_receive(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
	u8 value[0x10];
	s32 nibble;

	copy_aligned(value, arg3, 1);
	if (value[0] == 0xFF) {
		nibble = -1;
	} else {
		nibble = value[0] & 0xF;
	}
	juggernaut_player = nibble;
	return 1;
}
