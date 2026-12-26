#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 f00[0x5C];
    u8 f5C[4];
    u8 f60[0x34];
    s32 f94;
    u8 f98[0x20];
} T_004A89A0;

extern T_004A89A0 quick_select[];
extern char quick_select_ammo_format[];
extern void libc_sprintf(void *dst, void *fmt, s32 v, s64 v2);

/* Formats the ammo count to the same width as the maximum, when a maximum is shown. */
void quick_select_set_ammo_text(s32 player, s64 ammo) {
    T_004A89A0 *menu = &quick_select[player];
    s32 width = menu->f94;
    if (width != 0) {
        libc_sprintf(&menu->f5C, quick_select_ammo_format, width, ammo);
    }
}
