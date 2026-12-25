#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct { u8 pad[0x10]; s32 f10; u8 pad14[0x1E4 - 0x14]; s32 f1E4; } State;
extern void memcard_screen_set_state(s32);
extern State memcard_state;
extern s32 is_online_game;
extern s32 D_0021EDD8;
s32 memcard_screen_delay = 5;

/* Resets the memory card screen: clears the skip flag in two modes off, clears the stored card
   status, enters state 4 and sets a 5-frame delay. */
void func_00464C20(void) {
    if (is_online_game == 0 && D_0021EDD8 == 0) {
        memcard_state.f1E4 = 0;
    }
    memcard_state.f10 = 0;
    memcard_screen_set_state(4);
    memcard_screen_delay = 5;
}

extern int D_0021EE54, D_0021EE58;
typedef struct Type1 {
    char p[8];
    s32 card_type;
    u32 unknownC;
    int card_status;
    char q[0x14];
    s32 bad_sections;
    char q2[0x198];
    int f1C4;
    int f1C8;
    int f1CC;
    int f1D0;
    s32 error;
    char r[0xC];
    int f1E4;
} Type1;
extern void func_00465338(int);

extern s32 memcard_screen_state;
extern s32 memcard_screen_frames;
extern u8 D_002213E8;
extern void (*memcard_screen_handlers[])(void);

/* Updates the memory card screen once: counts down its delay, marks it shown when there is an
   error, a bad save or a card message, then runs the handler of the current state and counts the
   frames spent in it. */
void func_00464B60(void)
{
    s32 delay = (u32)memcard_screen_delay - 1;
    s32 state;

    memcard_screen_delay = delay > -1 ? delay : 0;
    if (((Type1 *)&memcard_state)[0].error ||
        (((Type1 *)&memcard_state)[0].card_type == 2 && ((Type1 *)&memcard_state)[0].card_status) ||
        ((Type1 *)&memcard_state)[0].bad_sections > 0) {
        D_002213E8 = 1;
    }
    state = memcard_screen_state;
    memcard_screen_handlers[state]();
    memcard_screen_frames = (u32)memcard_screen_frames + 1;
    if (memcard_screen_state != state) {
        memcard_screen_frames = 0;
    }
}
