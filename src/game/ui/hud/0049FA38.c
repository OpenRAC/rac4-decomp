#include "common.h"
#include "names/game.h"
typedef struct { char pad[0x2c]; int value; char rest[0x1d0]; } Type1;
extern Type1 D_00307254[];
extern int gui_context_current(void);
extern void func_0049F828(int, int, float *, float *, float *, float *);
extern void func_0049BFC0(int, int, int, float, float, float, float);
extern void gui_element_set_color(unsigned int, unsigned int);
static inline unsigned int add(unsigned int a, unsigned int b) { return a + b; }
/* Moves the highlight box to the selected row of the current list and colors its text. */
void func_0049FA38(void) {
    float a, b, c, d;
    int context = gui_context_current();
    Type1 *list = &D_00307254[context];
    func_0049F828(context, list->value, &a, &b, &c, &d);
    func_0049BFC0(context, 0, 0, a, b, c, d);
    gui_element_set_color(add((unsigned int)context << 6, add((unsigned int)list->value << 1, 0x14000eu)), 0x80d0d0d0);
}
