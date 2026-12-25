#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct {
    int f0;
    unsigned int flags;
    char pad[0x174];
} State;
extern State results_screen_state[];
extern void fill_words(void *, int, unsigned int);
extern void *func_004B2160(void);
extern int gui_context_current(void), func_00505C90(void *), gui_context_select(int);
extern void func_00501498(void *);
/* Adds a player to the results screen's viewer mask, clearing its state and opening it first
   when the mask was empty. */
void func_004B21C0(int player)
{
    State *state = results_screen_state;
    if (!state->flags) {
        int previous_context;
        fill_words(state, 0, 0x17C);
        previous_context = gui_context_current();
        gui_context_select(4);
        func_00501498(func_004B2160());
        func_00505C90(func_004B2160());
        gui_context_select(previous_context);
    }
    state->flags |= 1u << player;
}
