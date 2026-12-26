#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct {
    int f0;
    unsigned int flags;
    char pad[0x174];
} ResultsScreen;
extern ResultsScreen results_screen_state[];
extern void fill_words(void *, int, unsigned int);
extern void *results_screen_get(void);
extern int gui_context_current(void), gui_queue_screen(void *), gui_context_select(int);
extern void gui_id_base_reset(void *);
/* Adds a player to the results screen's viewer mask, clearing its state and opening it first
   when the mask was empty. */
void results_screen_open(int player)
{
    ResultsScreen *state = results_screen_state;
    if (!state->flags) {
        int previous_context;
        fill_words(state, 0, 0x17C);
        previous_context = gui_context_current();
        gui_context_select(4);
        gui_id_base_reset(results_screen_get());
        gui_queue_screen(results_screen_get());
        gui_context_select(previous_context);
    }
    state->flags |= 1u << player;
}
