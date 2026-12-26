#include "common.h"
#include "names/game.h"
typedef struct {
    s32 mode;
    s32 flags;
    char rest[0x20];
} State;
extern State D_003094F8[];
extern s32 gui_context_current(void);
extern void gui_id_base_clear(void *);
extern void func_004AFDB8(void);
/* Per-frame handler of an overlay with a per-player state: clears state 1, removes the overlay
   in state 2, and calls func_004AFDB8 while flag bit 0 is set. */
void func_004AFD20(void *descriptor)
{
    State *state = &D_003094F8[gui_context_current()];
    switch (state->mode) {
    case 0:
        break;
    case 1:
        state->mode = 0;
        break;
    case 2:
        gui_id_base_clear(descriptor);
        break;
    }
    if (state->flags & 1)
        func_004AFDB8();
}
