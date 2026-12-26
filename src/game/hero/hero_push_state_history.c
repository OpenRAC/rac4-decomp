#include "common.h"
#include "names/game.h"

typedef struct Hero {
    u8 pad000[0x370];
    s32 state_frames;
    u8 pad374[0x25CC - 0x374];
    s32 state;
    s32 f25D0;
    s32 f25D4;
    s32 previous_state;
    s32 f25DC;
    s32 previous_state_frames;
    s32 older_state;
    s32 f25E8;
    s32 state_history[8];
    s32 f260C[8];
    s32 state_frames_history[8];
    s32 history_count;
} Hero;

/* pushes the current entry onto the three 8-deep history arrays and shifts the last-entry fields */
void hero_push_state_history(Hero *p) {
    s32 i;
    s32 n;
    s32 c;

    n = p->history_count;
    if (n >= 8) {
        n = 7;
    }
    for (i = n - 1; i >= 0; i--) {
        p->state_history[i + 1] = p->state_history[i];
        p->f260C[i + 1] = p->f260C[i];
        p->state_frames_history[i + 1] = p->state_frames_history[i];
    }
    c = p->history_count + 1;
    p->history_count = (c < 9) ? c : 8;
    p->state_history[0] = p->state;
    p->f260C[0] = p->f25D4;
    p->state_frames_history[0] = p->state_frames;
    p->older_state = p->previous_state;
    p->f25E8 = p->f25DC;
    p->previous_state_frames = p->state_frames;
    p->previous_state = p->state;
    p->f25DC = p->f25D4;
}
