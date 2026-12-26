#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x14];
    s32 level;
    u8 pad18[0x20 - 0x18];
} SaveMenuEntry;

typedef struct {
    u8 pad0[0x18];
    s16 f18;
    u8 pad1A[0x20 - 0x1A];
    SaveMenuEntry e[13];
    u8 pad1C0[0x1C4 - 0x1C0];
    s32 f1C4;
    u8 pad1C8[4];
    s32 f1CC;
} Type1719C8;

extern Type1719C8 memcard_state_pal;
extern s32 is_online_game;
extern s32 memcard_screen_reply;
extern s32 memcard_request_flags;
s32 D_0021F1EC = 0;
void (*D_0021F1D8)(void) = 0;

void memcard_screen_set_state(s32 a0);

/* Once the card job is idle, decides, probably for an overwrite question, whether the chosen
   slot may be used without asking (empty slot, a reply already given or request bit 0x4000). If
   so it runs the callback, selects the slot and goes to state 25, otherwise to state 31. */
void memcard_screen_update_check_overwrite(void) {
    if (memcard_state_pal.f1C4 == 2 && memcard_state_pal.f1CC < 0) {
        s32 flag = 0;
        if ((is_online_game == 0 && memcard_state_pal.e[D_0021F1EC].level == -1) || memcard_screen_reply != 0 ||
            (memcard_request_flags & 0x4000)) {
            flag = 1;
        }
        if (flag) {
            memcard_request_flags &= ~0x4000;
            if (D_0021F1D8 != 0) {
                D_0021F1D8();
                D_0021F1D8 = 0;
            }
            memcard_state_pal.f18 = D_0021F1EC;
            memcard_screen_set_state(0x19);
        } else {
            memcard_screen_set_state(0x1F);
        }
    }
}
