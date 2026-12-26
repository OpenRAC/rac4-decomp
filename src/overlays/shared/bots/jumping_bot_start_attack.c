#include "common.h"
#include "names/levels.h"
void jumping_bot_enter_attack(void *, s16);             /* extern */
s16 jumping_bot_choose_attack();                            /* extern */

/* Clears the byte at vars+0x504, chooses an attack if none is pending, and starts it. */
void jumping_bot_start_attack(void *moby) {
    void *vars;

    vars = (*(void **)((u8 *)(moby) + 0xAC));
    (*(s8 *)((u8 *)(vars) + 0x504)) = 0;
    if ((*(s16 *)((u8 *)(vars) + 0x4FE)) == -1) {
        (*(s16 *)((u8 *)(vars) + 0x4FE)) = jumping_bot_choose_attack();
    }
    jumping_bot_enter_attack(moby, (*(s16 *)((u8 *)(vars) + 0x4FE)));
}
