/* cflags: -G0 */
#include "common.h"
#include "names/resident_data.h"

extern s32 online_session_state;
/* Update an observed global or memory field. */

/* Writes 2 to the first word of the game settings block at 0x172160. */
void func_L00_00747D90(void) {
    online_session_state = 2;
}
