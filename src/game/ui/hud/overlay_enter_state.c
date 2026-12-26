#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"
/* US game-mode initializer, adapted from src/pal/game/ui/hud/overlay_enter_state.c at 3181de05. */

typedef struct Game {
    u8 pad0[0x40];
    s32 mode;
    u8 pad44[0x10];
    s32 mode_argument;
    s32 step;
    s32 x5C[4];
    s32 x6C[4];
    s16 hide;
    s16 x7E;
    s32 x80;
    u8 pad84[0x4];
    s32 x88;
    u8 pad8C[0xC];
    s32 message_text_id;
    s32 message_buttons;
    s32 message_callback;
} Game;

typedef void (*Callback)(void);

extern Game overlay_state;
extern s32 overlay_current_mode;
extern s32 D_00171B2C[];
extern s32 game_state;
extern u8 language_setting[];

extern s32 game_state_get_stacked(void);
extern void snd_queue_command_16(s32);
extern void func_00489458(s32);
extern Callback *class_vtable_get(s32, s32, s32);
extern void sound_play_by_index(s32, s32, s32);
extern char *text_get(s32);
extern void ui_message_box_open(s32, char *, s32, s32, s32, s32, s32, f32);

// Starts game mode `mode` (0 keeps the current one): stores it with arg, resets
// the mode state, runs the registered start callback and, for modes 9, 0x10
// and 2, passes the matching text to `sound_play_by_index` or `ui_message_box_open`.
void overlay_enter_state(s32 mode, s32 arg) {
    Callback *cb;
    s32 i;
    Game *g;
    s32 flag;
    f32 f;

    if (mode == 0) {
        mode = overlay_state.mode;
    }
    overlay_current_mode = mode;
    if (mode == 5) {
        overlay_state.x80 = D_00171B2C[0];
    } else {
        overlay_state.x80 = 0;
    }
    g = &overlay_state;
    g->mode_argument = arg;
    g->x7E = mode == 11;
    g->mode = mode;
    g->hide = 0;
    g->step = 0;
    if (game_state_get_stacked() == 3 || game_state_get_stacked() == 0x10) {
        flag = 0;
    } else {
        flag = 1;
    }
    g->x88 = flag;
    if (game_state != 3) {
        snd_queue_command_16(1);
        if (mode != 11) {
            func_00489458(0);
        }
    }
    for (i = 0; i < 4; i++) {
        overlay_state.x5C[i] = 0;
        overlay_state.x6C[i] = 0;
    }
    cb = class_vtable_get(0x2120, 0, 12);
    if (cb != 0 && *cb != 0) {
        (*cb)();
    }
    if (mode == 9) {
        sound_play_by_index(0x12, 0, 0);
    } else if (mode == 0x10) {
        ui_message_box_open(4, text_get(overlay_state.message_text_id), overlay_state.message_callback, overlay_state.message_buttons, 0, 0, 0, -1.0f);
    } else if (mode == 2) {
        f = 0.35f;
        if (language_setting[0] == 4) f = 0.4f;
        ui_message_box_open(4, text_get(0x3464), 0, 1, 0, 0, 0, f);
    }
}
