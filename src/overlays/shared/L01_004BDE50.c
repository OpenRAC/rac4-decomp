#include "common.h"
#include "names/resident_data.h"
extern s32 game_state;
/* While the game state is 2, clears the moby's byte at 0x31 and sets flag 1 at 0x34; otherwise
   sets the byte to 1 and clears the flag. */
void func_L01_004BDE50(void *moby) {
 if (game_state == 2) {
  *(s8 *)((u8 *)moby + 0x31) = 0;
  *(u16 *)((u8 *)moby + 0x34) |= 1;
 } else {
  *(s8 *)((u8 *)moby + 0x31) = 1;
  *(u16 *)((u8 *)moby + 0x34) &= 0xfffe;
 }
}
