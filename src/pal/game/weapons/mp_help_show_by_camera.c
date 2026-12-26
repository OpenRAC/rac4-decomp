#include "common.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

typedef struct { u8 pad[0xA8]; u8 flags[0x100]; } Tab_005281D0;
extern Tab_005281D0 game_settings;
extern void mp_help_queue_message(u8 *, u8 *);
extern void mp_help_mark_shown(u8 *, u8 *);

/* PAL: from rac3-decomp's func_L39_00648A20 */
void mp_help_show_by_camera(u8 *self, u8 *arg, u8 *third) {
    if (game_settings.flags[*(s32 *)(self + 0x2f10)]) {
        mp_help_queue_message(self, third);
    } else {
        mp_help_queue_message(self, arg);
    }
    mp_help_mark_shown(self, arg);
}
