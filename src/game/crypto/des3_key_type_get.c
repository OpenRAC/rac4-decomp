/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004F7050 (src/levels/39_multiplayer_menu/L39_004F62B0.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 des3_key_type[];

/* Stores the address of the table `des3_key_type` in *arg0 and returns 1.
 * Parameter arg0 receives the table. */
s32 des3_key_type_get(void **out) {
    *out = des3_key_type;
    return 1;
}
