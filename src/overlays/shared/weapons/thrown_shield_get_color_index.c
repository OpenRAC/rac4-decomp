/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern s32 multiplayer_match_mode;
extern s32 func_00669348(void);

typedef struct {
    u8 pad_000[0x2F10];
    s32 player_index;
} ViewCheckHero;

/* Returns 1 while the global mode flag equals 1 and the helper agrees, else 0/1 from the object's field at 0x2F10. */
s32 thrown_shield_get_color_index(ViewCheckHero *arg0) {
    s32 var_v1 = 1;

    if (multiplayer_match_mode == 1) {
        var_v1 = func_00669348();
    } else if (arg0->player_index != 0) {
        var_v1 = 0;
    }
    return var_v1;
}
