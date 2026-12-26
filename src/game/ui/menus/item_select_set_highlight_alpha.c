#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct {
    char pad[0x23];
    unsigned char alpha;
} Object;
typedef struct {
    char pad[0x20];
    Object *a, *b, *c;
    char tail[0x38];
} State;
extern State item_select_screens[];
extern int gui_context_current(void);
/* Swaps which of three objects of the current player's screen are opaque: with a nonzero flag
   only the first is visible, otherwise the other two. */
void item_select_set_highlight_alpha(int show_first)
{
    State *p = &item_select_screens[gui_context_current()];
    if (p->b && p->c && p->a) {
        if (show_first) {
            p->b->alpha = 0;
            p->c->alpha = 0;
            p->a->alpha = 128;
        } else {
            p->b->alpha = 128;
            p->c->alpha = 128;
            p->a->alpha = 0;
        }
    }
}
