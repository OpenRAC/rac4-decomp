#include "common.h"
/* Returns the attack type: pvars +0x42C (2 if zero) when a record is linked at +0x410, otherwise
   3. */
s32 func_L01_0045C658(const u8 *moby)
{
 const u8 *pvars=*(const u8 **)(moby+0xAC);
 if (*(const s32 *)(pvars+0x410)!=0) {
  s32 type=*(const s32 *)(pvars+0x42C);
  return type!=0 ? type : 2;
 }
 return 3;
}
