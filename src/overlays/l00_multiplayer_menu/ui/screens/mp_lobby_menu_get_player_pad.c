#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x1C4];
    s32 buttons_pressed;
    u8 pad1C8[0x559 - 0x1C8];
    u8 f559;
    u8 pad55A[0x5C0 - 0x55A];
} PadRecord;

extern PadRecord main_pad[8];
extern PadRecord *lobby_player_pads[2];

extern void mp_lobby_menu_set_unready(u8 *, s32);

/* Takes the first joined pad after the first one that has a button down. */
static __inline__ void find_second(u8 *menu) {
    PadRecord *pads = main_pad;
    PadRecord *pad = pads + 1;
    s32 i = 1;

    while (pad->f559 == 0 || !(pad->buttons_pressed & 0x6F)) {
        i++;
        if (i >= 8) {
            return;
        }
        pad++;
    }
    lobby_player_pads[1] = pad;
    *(s32 *)(menu + 0x2A0) = i;
}

/* The pad of the first or second player; looks for a second one with a button down while there is none. */
PadRecord *mp_lobby_menu_get_player_pad(u8 *menu, s32 player, s32 arg) {
    PadRecord *pad = NULL;

    if (player == 0) {
        if (lobby_player_pads[0] == NULL) {
            lobby_player_pads[0] = main_pad;
        }
        pad = lobby_player_pads[0];
    } else if (player == 1) {
        if (lobby_player_pads[1] != NULL && lobby_player_pads[1]->f559 == 0) {
            mp_lobby_menu_set_unready(menu, arg);
            lobby_player_pads[1] = NULL;
        }
        if (lobby_player_pads[1] == NULL) {
            find_second(menu);
        }
        pad = lobby_player_pads[1];
    }
    return pad;
}
