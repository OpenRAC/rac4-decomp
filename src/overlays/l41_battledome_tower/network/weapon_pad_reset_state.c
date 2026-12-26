#include "common.h"
#include "names/level_41.h"
#include "names/levels.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    u8 pad20[0x50];
    s32 f70;
    s8 f74;
    u8 pad75;
    s16 f76;
    s32 f78;
    s32 f7C;
    s32 f80;
    s32 f84;
    s32 f88;
    s32 f8C;
} State;

extern const s32 null_guber_uid;
extern s32 team_colors[];

/* Sets the object's state to its start values. */
void weapon_pad_reset_state(u8 *object) {
    State *state = *(State **)(object + 0xAC);
    s32 *table = team_colors;
    s32 kind;

    kind = null_guber_uid;
    state->f0 = 0;
    state->f4 = 0;
    state->f8 = table[20];
    state->fC = table[21];
    state->f74 = 10;
    state->f78 = 30;
    state->f10 = 0;
    state->f14 = 0;
    state->f18 = 0;
    state->f1C = 0;
    state->f70 = -1;
    state->f80 = -1;
    state->f7C = 0;
    state->f76 = 0;
    state->f84 = 0;
    state->f8C = kind;
    state->f88 = 0;
}
