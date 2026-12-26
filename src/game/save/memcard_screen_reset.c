#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct { u8 pad[0x10]; s32 card_status; u8 pad14[0x1E4 - 0x14]; s32 save_requested; } State;
extern void memcard_screen_set_state(s32);
extern State memcard_state;
extern s32 is_online_game;
extern s32 D_0021EDD8;
s32 memcard_screen_delay = 5;

/* Resets the memory card screen: clears the skip flag in two modes off, clears the stored card
   status, enters state 4 and sets a 5-frame delay. */
void memcard_screen_reset(void) {
    if (is_online_game == 0 && D_0021EDD8 == 0) {
        memcard_state.save_requested = 0;
    }
    memcard_state.card_status = 0;
    memcard_screen_set_state(4);
    memcard_screen_delay = 5;
}

extern int net_idle_timeout_reached, D_0021EE58;
typedef struct MemcardState {
    char p[8];
    s32 card_type;
    u32 unknownC;
    int card_status;
    char q[0x14];
    s32 bad_sections;
    char q2[0x198];
    int f1C4;
    int f1C8;
    int queued_state;
    int queued_port;
    s32 error;
    char r[0xC];
    int save_requested;
} MemcardState;
extern void func_00465338(int);

extern s32 memcard_screen_state;
extern s32 memcard_screen_frames;
extern u8 D_002213E8;
extern void (*memcard_screen_handlers[])(void);

/* Updates the memory card screen once: counts down its delay, marks it shown when there is an
   error, a bad save or a card message, then runs the handler of the current state and counts the
   frames spent in it. */
void memcard_screen_update(void)
{
    s32 delay = (u32)memcard_screen_delay - 1;
    s32 state;

    memcard_screen_delay = delay > -1 ? delay : 0;
    if (((MemcardState *)&memcard_state)[0].error ||
        (((MemcardState *)&memcard_state)[0].card_type == 2 && ((MemcardState *)&memcard_state)[0].card_status) ||
        ((MemcardState *)&memcard_state)[0].bad_sections > 0) {
        D_002213E8 = 1;
    }
    state = memcard_screen_state;
    memcard_screen_handlers[state]();
    memcard_screen_frames = (u32)memcard_screen_frames + 1;
    if (memcard_screen_state != state) {
        memcard_screen_frames = 0;
    }
}
