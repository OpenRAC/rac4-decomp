#include "common.h"
#include "names/level_00.h"
extern u8 *mp_session;

/* Clears the flag at +0xC of the city list unless the lobby's flag at +0x1D is set. */
void func_L00_00773090(void) {
    u8 *lobby=mp_session; u8 flag=lobby[0x1D]; u8 *cities=*(u8**)(lobby+0x54); if(flag==0)cities[0xC]=0;
}
