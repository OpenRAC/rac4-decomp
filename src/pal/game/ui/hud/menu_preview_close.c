#include "common.h"
#include "pal/record_001F1480.h"
#include "pal/menu_selection_00327A60.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"
extern s32 snd_queue_command_17(s32), snd_dispatch_callbacks(void);
extern void music_request_stop(void);
extern s32 message_request_pal(s16, s16, s16, s32, f32, f32, f32, f32);
extern s32 is_online_game;
/* Leaves the preview screen: restarts the stream, shows one of two one-time messages outside
   mode 1 and marks no item as previewed. */
void menu_preview_close(void)
{
    snd_queue_command_17(0xCD);
    music_request_stop();
    snd_dispatch_callbacks();
    if (is_online_game != 1) {
        if (!message_records[1664].f0)
            message_request_pal(0x2FAB, 0x680, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
        else if (!message_records[1665].f0)
            message_request_pal(0x2FAC, 0x681, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
    }
    menu_preview[0].item = -1;
    menu_preview[0].slot = -1;
}
