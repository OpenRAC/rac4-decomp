/* cflags: -G0 */
/* C adapted from rac4-decomp `difficulty_menu_choose_2` (commit 5d517a2) */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"


extern s32 gui_context_current(void);
extern u8 difficulty_menu_screens[];

/* Calls the handler stored at +0x10 of the current player's 0x1C-byte table entry with 3. */

/* Calls the choice callback of the current player's difficulty screen with 3. */
void difficulty_menu_choose_3(void) {
    u8 *var7 = difficulty_menu_screens + gui_context_current() * 0x1C;
    (*(void (*)(s32))*(s32 *)(var7 + 0x10))(3);
}
