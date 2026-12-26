#include "common.h"
#include "names/game.h"

typedef struct {
    u8 p0[0x18]; s32 moby; s16 h1C; u8 p1e[2]; s32 w20; s32 w24; s32 w28; u8 is_active; u8 p2d[3];
    s32 w30; s32 controller; s32 w38; s32 w3C; s32 w40; s32 w44; s32 w48; s32 w4C; u8 sequence; u8 next_sequence;
} GuberType7;

/* Resets a type-7 guber to its unused values: no moby, no controller, and 1 for the next
   sequence number. */
void guber_type7_init(GuberType7 *guber) {
    guber->next_sequence = 1;
    guber->moby = 0;
    guber->w20 = 0;
    guber->h1C = 0;
    guber->w24 = -1;
    guber->w28 = -1;
    guber->is_active = 0;
    guber->w30 = 0;
    guber->controller = -1;
    guber->w48 = -1;
    guber->w38 = -1;
    guber->w44 = -1;
    guber->w3C = -1;
    guber->w40 = -1;
    guber->sequence = 0;
    guber->w4C = -1;
}
