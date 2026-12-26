#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct { char pad[0x2c]; int value; char rest[0x1d0]; } Type1;
extern Type1 ui_lists[];
extern int gui_context_current(void);
extern void ui_list_get_row_rect(int, int, float *, float *, float *, float *);
extern void ui_box_set_rect(int, int, int, float, float, float, float);
extern void gui_element_set_color(unsigned int, unsigned int);
static inline unsigned int add(unsigned int a, unsigned int b) { return a + b; }
/* Moves the highlight box to the selected row of the current list and colors its text. */
void ui_list_highlight_selection(void) {
    float a, b, c, d;
    int context = gui_context_current();
    Type1 *list = &ui_lists[context];
    ui_list_get_row_rect(context, list->value, &a, &b, &c, &d);
    ui_box_set_rect(context, 0, 0, a, b, c, d);
    gui_element_set_color(add((unsigned int)context << 6, add((unsigned int)list->value << 1, 0x14000eu)), 0x80d0d0d0);
}
