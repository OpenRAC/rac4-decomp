#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s32 snd_dispatch_callbacks(void);
extern void snd_queue_command_17(s32 arg0);
extern void music_request_stop(void);
extern void message_request(s32, s32, s32, s32, f32, f32, f32, f32);

typedef struct Type1 {
    u8 pad0[0x4E00];
    u16 f4E00;
    u8 pad4E02[0xA];
    u16 f4E0C;
} Type1;

typedef struct MenuPreview {
    u8 pad0[0x8];
    s16 previewed_item;
    s16 fA;
} MenuPreview;

extern s32 is_online_game;
extern Type1 message_records[];
extern MenuPreview menu_preview[];

/* Leaves the preview screen: restarts the stream, shows one of two one-time messages outside
   mode 1 and marks no item as previewed. */
void menu_preview_close(void) {
    snd_queue_command_17(0xCD);
    music_request_stop();
    snd_dispatch_callbacks();
    if (is_online_game != 1) {
        if (message_records[0].f4E00 == 0) {
            message_request(0x2FAB, 0x680, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
        } else if (message_records[0].f4E0C == 0) {
            message_request(0x2FAC, 0x681, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
        }
    }
    menu_preview[0].previewed_item = -1;
    menu_preview[0].fA = -1;
}
