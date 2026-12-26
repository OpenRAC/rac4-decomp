#include "common.h"
#include "names/game.h"

typedef struct {
    u8 pad00[0x34];
    f32 x;
    f32 y;
    u8 pad3C[4];
    u16 flags;
    u8 pad42[6];
    f32 step;
    s16 delay;
    s16 timer;
    u8 pad50;
    u8 mode;
} ScrollState;

typedef struct {
    u8 pad00[0x40];
    ScrollState *state;
} ScrollOwner;

/* Scrolls a text that is too long for its box: waits (mode 0), moves by the step (mode 1), then waits
 * at the end (mode 2) and starts over. Flag 0x200 wraps the text around instead of waiting. */
void ui_text_widget_advance_scroll(ScrollOwner *owner, f32 *position, f32 start, f32 threshold)
{
    if (threshold <= start && !(owner->state->flags & 0x100)) {
        return;
    }

    switch (owner->state->mode) {
    case 0:
        if (owner->state->flags & 0x40) {
            *position = start + 0.005f;
        }
        if (--owner->state->timer <= 0) {
            owner->state->timer = 0;
            owner->state->mode = 1;
        }
        break;
    case 1:
        if (threshold <= -*position) {
            if (owner->state->flags & 0x200) {
                *position -= threshold;
                owner->state->mode = 3;
            } else {
                owner->state->timer = owner->state->delay;
                owner->state->mode = 2;
            }
        }
        *position -= owner->state->step;
        break;
    case 2:
        if (--owner->state->timer <= 0) {
            owner->state->mode = 1;
            owner->state->timer = 0;
            *position = start + 0.005f;
        }
        break;
    }
}
